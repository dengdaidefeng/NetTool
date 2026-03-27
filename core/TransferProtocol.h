//
// Created by WIND on 2026/3/20.
//

#ifndef NETTOOL_TRANSFERPROTOCOL_H
#define NETTOOL_TRANSFERPROTOCOL_H

#include <cstdint>

#pragma pack(push, 1)

enum class MsgType : uint8_t {
    TextChat = 0x01,    // 普通聊天文本
    FileHeader = 0x02,  // 文件信息头 (告诉对方准备接客: 文件名+总大小)
    FileData = 0x03,    // 文件数据块
    TransferEnd = 0x04  // 传输结束标志
};

// 核心协议头 (总共 13 字节)
struct TransferHeader {
    uint32_t magic;       // 魔数 (防呆标志)， 0x43554954
    uint8_t  msgType;     // 消息类型 (上面定义的枚举)
    uint32_t sequence;    // 序列号 (从 0 开始递增，用于 UDP 算丢包率)
    uint32_t payloadLen;  // 紧跟在这个头部后面的真实数据长度
};

#pragma pack(pop)

#endif //NETTOOL_TRANSFERPROTOCOL_H
