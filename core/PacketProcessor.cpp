//
// Created by WIND on 2026/1/12.
//
#include "PacketProcessor.h"
#include "ProtocolHeader.h"
#include <QDateTime>
#include <QHostAddress>

#ifdef Q_OS_WIN

#include <winsock2.h>

#else

#include <arpa/inet.h>

#endif

PacketProcessor::PacketProcessor(QObject *parent) : QObject(parent) {}

PacketProcessor::~PacketProcessor() = default;

void PacketProcessor::packetReceived(const u_char *data, int len, int linkType) {
    PacketInfo info;
    info.len = len;
    info.linkType = linkType;
    info.timeStr = QDateTime::currentDateTime().toString("HH:mm:ss.zzz");
    info.rawData = QByteArray((const char *) data, len);

    info.previewHex = rawDataToHex(data, len > 16 ? 16 : len);
    if (len > 16) info.previewHex.append("...");

    //14字节协议头
    if (linkType == 1) {
        if (len >= sizeof(EthernetHeader)) {
            parseEthernet(data, len, info);
        }
        //else 坏包
    }
    //16字节协议头
    else if (linkType == 113) {
        processParse(data, info);
    }
    else if (linkType == 231) {
        // DLT_DBUS: Linux 进程间通信总线
        info.protocol = "D-Bus";
        info.info = "Linux IPC Message (Non-Network)";
    }
    else {
        info.protocol = "Unsupported Link";
    }

    emit packetProcessed(info);
}

QString PacketProcessor::rawDataToHex(const u_char *data, int len) {
    QByteArray bytes((const char *) data, len);
    auto res = bytes.toHex(' ').toUpper();

    return res;
}

void PacketProcessor::parseEthernet(const u_char *data, int len, PacketInfo &info) {
    //取前14字节作为以太网头
    const auto *eth = (const EthernetHeader *) data;
    //大端转小端
    uint16_t ethType = ntohs(eth->type);

    //ipv4
    if (ethType == 0x0800) {
        parseIPv4(data + sizeof(EthernetHeader), info);
    } else if (ethType == 0x86dd) {
        parseIPv6(data + sizeof(EthernetHeader), info);
    } else if (ethType == 0x0806) {
        info.protocol = "ARP";
        info.info = "Address Resolution Protocol";
    } else {
        //未知协议
        info.protocol = "Unknown (0x" + QString::number(ethType, 16) + ")";
    }
}

void PacketProcessor::parseIPv4(const u_char *ipPtr, PacketInfo &info) {
    const auto *ip = (const IpHeader *) ipPtr;

    in_addr srcAddr{}, destAddr{};
    srcAddr.s_addr = ip->srcIp;
    destAddr.s_addr = ip->destIp;
    info.sourceIP = QString::fromLatin1(inet_ntoa(srcAddr));
    info.destIP = QString::fromLatin1(inet_ntoa(destAddr));

    int ipHeaderLen = (ip->ver_ihl & 0x0F) * 4;

    int transLen = ntohs(ip->totalLen) - ipHeaderLen;

    parseTransport(ipPtr + ipHeaderLen, transLen, ip->protocol, info);
}

void PacketProcessor::parseIPv6(const u_char *ipPtr, PacketInfo &info) {
    const auto *ip6 = (const Ipv6Header *) ipPtr;

    QHostAddress src(ip6->srcIp);
    QHostAddress dest(ip6->destIp);
    info.sourceIP = src.toString();
    info.destIP = dest.toString();

    info.protocol = "IPv6";

    int transLen = ntohs(ip6->payloadLen);

    parseTransport(ipPtr + 40, transLen, ip6->nextHeader, info);
}

void PacketProcessor::parseTransport(const u_char *transPtr, int transLen, uint8_t proto, PacketInfo &info) {
    auto appendPort = [](QString &ipStr, uint16_t port) {
        if (ipStr.contains(":")) {
            ipStr = QString("[%1]:%2").arg(ipStr).arg(port);
        } else {
            ipStr = QString("%1:%2").arg(ipStr).arg(port);
        }
    };

    if (proto == 6) {
        QString ed = QString(info.protocol == "IPv6" ? " (v6)" : "");
        info.protocol = "TCP" + ed;
        const auto *tcp = (const TcpHeader *) transPtr;

        uint16_t srcPort = ntohs(tcp->srcPort);
        uint16_t desPort = ntohs(tcp->destPort);
        appendPort(info.sourceIP, srcPort);
        appendPort(info.destIP, desPort);

        int tcpHeaderLen = ((tcp->offset_res >> 4) & 0x0f) * 4;
        auto payloadPtr = transPtr + tcpHeaderLen;

        int payloadLen = transLen - tcpHeaderLen;

        if (payloadLen > 0 && payloadLen <= info.len) {
            info.payload = QByteArray((const char*)payloadPtr, payloadLen);
        }

        if (srcPort == 443 || desPort == 443) {
            info.protocol = "HTTPS" + ed;

            if (payloadLen > 0) {
                if (payloadPtr[0] == 0x16) {
                    info.info = "TLSv1.x Handshake";
                } else if (payloadPtr[0] == 0x17) {
                    info.info = "TLSv1.x Application Data";
                } else {
                    info.info = "HTTPS Encrypted Traffic";
                }
            } else {
                info.info = "HTTPS (Empty ACK)";
            }
        }
        else if (srcPort == 80 || desPort == 80 || srcPort == 8080 || desPort == 8080) {
            info.protocol = "HTTP" + ed;

            if (payloadLen > 0) {
                QByteArray payloadStr((const char*)payloadPtr, qMin(8, payloadLen));
                if (payloadStr.startsWith("GET ") || payloadStr.startsWith("POST") || payloadStr.startsWith("HTTP")) {
                    const char* endOfLine = strstr((const char*)payloadPtr, "\r\n");
                    if (endOfLine) {
                        int lineLen = endOfLine - (const char*)payloadPtr;
                        lineLen = qMin(lineLen, 80);
                        info.info = QString::fromUtf8((const char*)payloadPtr, lineLen) + " ...";
                    }
                } else {
                    info.info = "HTTP Continuation / Binary Data";
                }
            } else {
                info.info = "HTTP (Empty ACK)";
            }
        }
        else {
            info.info = QString("Seq: %1 -> Ack: %2")
                    .arg(ntohl(tcp->seq)).arg(ntohl(tcp->ack));
        }
    }
    else if (proto == 17) {
        info.protocol = "UDP" + QString(info.protocol == "IPv6" ? " (v6)" : "");
        const auto *udp = (const UdpHeader *) transPtr;

        uint16_t srcPort = ntohs(udp->srcPort);
        uint16_t desPort = ntohs(udp->destPort);
        appendPort(info.sourceIP, srcPort);
        appendPort(info.destIP, desPort);

        int payloadLen = transLen - 8;
        if (payloadLen > 0 && payloadLen <= info.len) {
            info.payload = QByteArray((const char*)(transPtr + 8), payloadLen);
        }

        info.info = QString("Len = %1").arg(ntohs(udp->len));
    }
    else if (proto == 1) {
        info.protocol = "ICMP";
        info.info = "Ping Packet";
    }
    else if (proto == 58) {
        info.protocol = "ICMPv6";
        info.info = "Ping Packet (v6)";
    }
    else {
        info.protocol = "Unknown IP (" + QString::number(proto) + ")";
    }
}

void PacketProcessor::processParse(const u_char *data, PacketInfo &info) {
    if(info.len < 16) return;
    uint16_t protocol = ntohs(*(uint16_t *) (data + 14));

    if (protocol == 0x0800) {
        parseIPv4(data + 16, info);
    } else if (protocol == 0x86dd) {
        parseIPv6(data + 16, info);
    } else {
        info.protocol = "SLL/Unknown";
    }
}
