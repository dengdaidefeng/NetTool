//
// Created by WIND on 2026/3/4.
//

#ifndef NETTOOL_PROTOCOLHEADER_H
#define NETTOOL_PROTOCOLHEADER_H

#include <cstdint>

#pragma pack(push, 1)

//以太网帧头
struct EthernetHeader{
    uint8_t destMac[6];
    uint8_t srcMac[6];
    uint16_t type; //上层协议类型 （0x0800 = ipv4, 0x0806 = ARP）
};

//ipv4头
struct IpHeader{
    uint8_t ver_ihl;//版本4b+首部长度4b
    uint8_t tos;//服务类型
    uint16_t totalLen;//总长度
    uint16_t id;//表示
    uint16_t flags_fo;//标志+片偏移
    uint8_t ttl;//生存时间
    uint8_t protocol;
    uint16_t checkSum;
    uint32_t srcIp;
    uint32_t destIp;
};

struct Ipv6Header{
    uint32_t vtc_flow;//版本4b，流量类型8b，流标签20b
    uint16_t payloadLen;//载荷长度
    uint8_t nextHeader;//下一个头部
    uint8_t hopLimit;//跳数限制
    uint8_t srcIp[16];
    uint8_t destIp[16];
};

//Tcp头
struct TcpHeader{
    uint16_t srcPort;
    uint16_t destPort;
    uint32_t seq;
    uint32_t ack;
    uint8_t offset_res;//数据偏移4b+保留4b
    uint8_t flags;//标志位（SYN，ACK，FIN。。。
    uint16_t window;//窗口大小
    uint16_t checkSum;
    uint16_t urgentPtr;//紧急指针
};

//UdpHeader
struct UdpHeader{
    uint16_t srcPort;
    uint16_t destPort;
    uint16_t len;
    uint16_t checkSum;
};

#pragma pack(pop)

#endif //NETTOOL_PROTOCOLHEADER_H
