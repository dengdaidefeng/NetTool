//
// Created by WIND on 2026/3/11.
//
#include "PacketDetailDialog.h"
#include "ui_PacketDetailDialog.h"
#include "../core/ProtocolHeader.h"
#include <QHostAddress>

#ifdef Q_OS_WIN

#include <winsock2.h>
#include <ws2tcpip.h>

#else

#include <arpa/inet.h>
#include <netinet/in.h>

#endif

PacketDetailDialog::PacketDetailDialog(const QByteArray &rawData, int linkType, QWidget *parent):
        QDialog(parent),
        ui(new Ui::PacketDetailDialog)
{
    ui->setupUi(this);
    this->setWindowTitle("数据包详细信息");
    this->resize(600, 500);

    ui->treeWidget->setColumnWidth(0 ,200);

    buildTree(rawData, linkType);
}

PacketDetailDialog::~PacketDetailDialog() {
    delete ui;
}

QString macToStr(const uint8_t *mac){
    return QString("%1:%2:%3:%4:%5:%6")
    .arg(mac[0], 2, 16, QChar('0'))
    .arg(mac[1], 2, 16, QChar('0'))
    .arg(mac[2], 2, 16, QChar('0'))
    .arg(mac[3], 2, 16, QChar('0'))
    .arg(mac[4], 2, 16, QChar('0'))
    .arg(mac[5], 2, 16, QChar('0')).toUpper();
}

void PacketDetailDialog::buildTree(const QByteArray &rawData, int linkType) {
    auto data = (const u_char *) rawData.constData();
    auto len = rawData.length();

    int nextProtocol;
    int networkLayerOffset = 0;
    if (linkType == 1) {
        //坏包
        if (len < sizeof(EthernetHeader)) return;
        auto eth = (const EthernetHeader *) data;
        nextProtocol = ntohs(eth->type);
        networkLayerOffset = sizeof (EthernetHeader);

        auto ethNode = new QTreeWidgetItem(ui->treeWidget);
        ethNode->setText(0, "Ethernet II (以太网帧头)");
        ethNode->setText(1, QString("长度: 14 Bytes"));

        new QTreeWidgetItem(ethNode, QStringList() << "目标 MAC" << macToStr(eth->destMac));
        new QTreeWidgetItem(ethNode, QStringList() << "源 MAC" << macToStr(eth->srcMac));
        new QTreeWidgetItem(ethNode, QStringList() << "类型" << QString("0x%1")
                .arg(nextProtocol, 4, 16, QChar('0')));
    } else if (linkType == 113) {
        if (len < 16) return;

        nextProtocol = ntohs(*(uint16_t *) (data + 14));
        networkLayerOffset = 16;

        auto *sllNode = new QTreeWidgetItem(ui->treeWidget);
        sllNode->setText(0, "Linux Cooked Capture(SLL 虚拟帧头)");
        sllNode->setText(1, "16 Bytes");

        new QTreeWidgetItem(sllNode, QStringList() << "上层协议" << QString("0x%1")
                .arg(nextProtocol, 4, 16, QChar('0')));
    } else if (linkType == 231) {
        auto d_busNode = new QTreeWidgetItem(ui->treeWidget);
        d_busNode->setText(0, "D-Bus (Linux 进程间通信总线)");
        d_busNode->setText(1, QString::number(linkType));
        return;
    } else {
        auto errNode = new QTreeWidgetItem(ui->treeWidget);
        errNode->setText(0, "不支持的链路类型");
        errNode->setText(1, QString::number(linkType));
        return;
    }

    if (nextProtocol == 0x0800) {
        const auto *ip = (const IpHeader*)(data + networkLayerOffset);

        auto *ipNode = new QTreeWidgetItem(ui->treeWidget);
        ipNode->setText(0, "Internet Protocol Version 4 (IPv4)");

        int version = ip->ver_ihl >> 4;
        int ipHeaderLen = (ip->ver_ihl & 0x0F) * 4;

        ipNode->setText(1, QString("%1 Bytes").arg(ipHeaderLen));

        new QTreeWidgetItem(ipNode, QStringList() << "版本 (Version)"
            << QString::number(version));
        new QTreeWidgetItem(ipNode, QStringList() << "首部长度 (Header Length)"
            << QString("%1 bytes").arg(ipHeaderLen));
        new QTreeWidgetItem(ipNode, QStringList() << "服务类型 (TOS)" << QString("0x%1")
            .arg(ip->tos, 2, 16, QChar('0')));
        new QTreeWidgetItem(ipNode, QStringList() << "总长度 (Total Length)"
            << QString::number(ntohs(ip->totalLen)));
        new QTreeWidgetItem(ipNode, QStringList() << "标识 (Identification)"
            << QString("0x%1").arg(ntohs(ip->id), 4, 16, QChar('0')));
        new QTreeWidgetItem(ipNode, QStringList() << "生存时间 (TTL)" << QString::number(ip->ttl));

        QString protoName = QString::number(ip->protocol);
        if (ip->protocol == 6) protoName += " (TCP)";
        else if (ip->protocol == 17) protoName += " (UDP)";
        else if (ip->protocol == 1) protoName += " (ICMP)";
        new QTreeWidgetItem(ipNode, QStringList() << "上层协议 (Protocol)" << protoName);

        new QTreeWidgetItem(ipNode, QStringList() << "首部校验和 (Checksum)" << QString("0x%1").arg(ntohs(ip->checkSum), 4, 16, QChar('0')));

        in_addr srcAddr{}, destAddr{};
        srcAddr.s_addr = ip->srcIp;
        destAddr.s_addr = ip->destIp;
        new QTreeWidgetItem(ipNode, QStringList() << "源 IP 地址" << QString::fromLatin1(inet_ntoa(srcAddr)));
        new QTreeWidgetItem(ipNode, QStringList() << "目的 IP 地址" << QString::fromLatin1(inet_ntoa(destAddr)));

        int transOffset = networkLayerOffset + ipHeaderLen;
        uint8_t transProtocol = ip->protocol;

        if (transProtocol == 6) { // TCP
            const auto *tcp = (const TcpHeader*)(data + transOffset);

            auto *tcpNode = new QTreeWidgetItem(ui->treeWidget);
            tcpNode->setText(0, "Transmission Control Protocol (TCP)");

            int tcpHeaderLen = ((tcp->offset_res >> 4) & 0x0F) * 4;
            tcpNode->setText(1, QString("%1 Bytes").arg(tcpHeaderLen));

            new QTreeWidgetItem(tcpNode, QStringList() << "源端口 (Source Port)" << QString::number(ntohs(tcp->srcPort)));
            new QTreeWidgetItem(tcpNode, QStringList() << "目的端口 (Destination Port)" << QString::number(ntohs(tcp->destPort)));
            new QTreeWidgetItem(tcpNode, QStringList() << "序列号 (Sequence Number)" << QString::number(ntohl(tcp->seq)));
            new QTreeWidgetItem(tcpNode, QStringList() << "确认号 (Acknowledgment Num)" << QString::number(ntohl(tcp->ack)));

            QString flagsStr = QString("0x%1").arg(tcp->flags, 2, 16, QChar('0'));
            if (tcp->flags & 0x10) flagsStr += " [ACK]";
            if (tcp->flags & 0x08) flagsStr += " [PSH]";
            if (tcp->flags & 0x04) flagsStr += " [RST]";
            if (tcp->flags & 0x02) flagsStr += " [SYN]";
            if (tcp->flags & 0x01) flagsStr += " [FIN]";

            new QTreeWidgetItem(tcpNode, QStringList() << "标志位 (Flags)" << flagsStr);
            new QTreeWidgetItem(tcpNode, QStringList() << "窗口大小 (Window Size)" << QString::number(ntohs(tcp->window)));
            new QTreeWidgetItem(tcpNode, QStringList() << "校验和 (Checksum)" << QString("0x%1").arg(ntohs(tcp->checkSum), 4, 16, QChar('0')));

        }
        else if (transProtocol == 17) { // UDP
            const auto *udp = (const UdpHeader*)(data + transOffset);

            auto *udpNode = new QTreeWidgetItem(ui->treeWidget);
            udpNode->setText(0, "User Datagram Protocol (UDP)");
            udpNode->setText(1, "8 Bytes");

            new QTreeWidgetItem(udpNode, QStringList() << "源端口 (Source Port)" << QString::number(ntohs(udp->srcPort)));
            new QTreeWidgetItem(udpNode, QStringList() << "目的端口 (Destination Port)" << QString::number(ntohs(udp->destPort)));
            new QTreeWidgetItem(udpNode, QStringList() << "数据报长度 (Length)" << QString::number(ntohs(udp->len)));
            new QTreeWidgetItem(udpNode, QStringList() << "校验和 (Checksum)" << QString("0x%1").arg(ntohs(udp->checkSum), 4, 16, QChar('0')));
        }
        else if (transProtocol == 1) { // ICMP
            auto *icmpNode = new QTreeWidgetItem(ui->treeWidget);
            icmpNode->setText(0, "Internet Control Message Protocol (ICMP)");
        }
    }
    else if (nextProtocol == 0x86dd) {
        const auto *ip6 = (const Ipv6Header *) (data + networkLayerOffset);

        auto *ip6Node = new QTreeWidgetItem(ui->treeWidget);
        ip6Node->setText(0, "Internet Protocol Version 6 (IPv6)");
        ip6Node->setText(1, "40 Bytes (Fixed)");

        uint32_t vtc_flow = ntohl(ip6->vtc_flow);
        auto version = (vtc_flow >> 28) & 0x0F;
        auto trafficClass = (vtc_flow >> 20) & 0xFF;
        auto flowLabel = vtc_flow & 0xFFFFF;

        new QTreeWidgetItem(ip6Node, QStringList() << "版本 (Version)" << QString::number(version));
        new QTreeWidgetItem(ip6Node, QStringList() << "流量类型 (Traffic Class)"
                                                   << QString("0x%1").arg(trafficClass, 2, 16, QChar('0')));
        new QTreeWidgetItem(ip6Node, QStringList() << "流标签 (Flow Label)"
                                                   << QString("0x%1").arg(flowLabel, 5, 16, QChar('0')));

        new QTreeWidgetItem(ip6Node, QStringList() << "有效载荷长度 (Payload Length)"
                                                   << QString::number(ntohs(ip6->payloadLen)));
        new QTreeWidgetItem(ip6Node, QStringList() << "下一个头部 (Next Header)"
                                                   << QString::number(ip6->nextHeader));
        new QTreeWidgetItem(ip6Node, QStringList() << "跳数限制 (Hop Limit)" << QString::number(ip6->hopLimit));

        QHostAddress src(ip6->srcIp);
        QHostAddress dest(ip6->destIp);
        new QTreeWidgetItem(ip6Node, QStringList() << "源 IPv6 地址" << src.toString());
        new QTreeWidgetItem(ip6Node, QStringList() << "目的 IPv6 地址" << dest.toString());

        int transOffset = networkLayerOffset + 40;
        uint8_t currentProtocol  = ip6->nextHeader;

        // 0: Hop-by-Hop, 43: Routing, 44: Fragment, 50: ESP, 51: AH, 60: Destination Options
        while (currentProtocol == 0 or currentProtocol == 43 or currentProtocol == 44 or
               currentProtocol == 50 or currentProtocol == 51 or currentProtocol == 60)
        {
            if (transOffset + 2 > len) break;

            // 第 0 字节：Next Header
            // 第 1 字节：Header Ext Length (单位是 8 字节，不包含前 8 字节)
            uint8_t nextHdr = data[transOffset];
            uint8_t extLen = data[transOffset + 1];

            // 如果是分片头 (44)，长度固定是 8 字节
            int currentHeaderBytes = 0;
            if (currentProtocol == 44) {
                currentHeaderBytes = 8;
            }
            // 其他标准扩展头的计算公式
            else {
                currentHeaderBytes = (extLen + 1) * 8;
            }

            // 在界面上记录一下跳过了扩展头
            auto *extNode = new QTreeWidgetItem(ip6Node);
            extNode->setText(0, QString("IPv6 Extension Header (Proto: %1)").arg(currentProtocol));
            extNode->setText(1, QString("%1 Bytes").arg(currentHeaderBytes));

            // 指针往后跳
            transOffset += currentHeaderBytes;
            currentProtocol = nextHdr;
        }

        if (currentProtocol == 6) { // TCP
            const auto *tcp = (const TcpHeader *) (data + transOffset);

            auto *tcpNode = new QTreeWidgetItem(ui->treeWidget);
            tcpNode->setText(0, "Transmission Control Protocol (TCP)");

            new QTreeWidgetItem(tcpNode, QStringList() << "源端口" << QString::number(ntohs(tcp->srcPort)));
            new QTreeWidgetItem(tcpNode, QStringList() << "目的端口" << QString::number(ntohs(tcp->destPort)));
            new QTreeWidgetItem(tcpNode, QStringList() << "序列号 (Seq)" << QString::number(ntohl(tcp->seq)));
            new QTreeWidgetItem(tcpNode, QStringList() << "确认号 (Ack)" << QString::number(ntohl(tcp->ack)));
        } else if (currentProtocol == 17) { // UDP
            const auto *udp = (const UdpHeader *) (data + transOffset);

            auto *udpNode = new QTreeWidgetItem(ui->treeWidget);
            udpNode->setText(0, "User Datagram Protocol (UDP)");

            new QTreeWidgetItem(udpNode, QStringList() << "源端口" << QString::number(ntohs(udp->srcPort)));
            new QTreeWidgetItem(udpNode, QStringList() << "目的端口" << QString::number(ntohs(udp->destPort)));
            new QTreeWidgetItem(udpNode, QStringList() << "长度" << QString::number(ntohs(udp->len)));
        }
        else if (currentProtocol == 58) { // ICMPv6
            auto *icmp6Node = new QTreeWidgetItem(ui->treeWidget);
            icmp6Node->setText(0, "Internet Control Message Protocol v6 (ICMPv6)");

            // ICMPv6 的前两个字节分别是 Type(类型) 和 Code(代码)
            uint8_t type = data[transOffset];
            uint8_t code = data[transOffset + 1];

            // 翻译一下常见的类型
            QString typeStr = QString::number(type);
            if (type == 128) typeStr += " (Echo Request / Ping)";
            else if (type == 129) typeStr += " (Echo Reply)";
            else if (type == 133) typeStr += " (Router Solicitation)";
            else if (type == 135) typeStr += " (Neighbor Solicitation / 类 ARP 请求)";
            else if (type == 136) typeStr += " (Neighbor Advertisement / 类 ARP 应答)";

            new QTreeWidgetItem(icmp6Node, QStringList() << "类型 (Type)" << typeStr);
            new QTreeWidgetItem(icmp6Node, QStringList() << "代码 (Code)" << QString::number(code));
        }
    }

    ui->treeWidget->expandAll();
}