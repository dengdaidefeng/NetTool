//
// Created by WIND on 2026/1/12.
//

#ifndef NETTOOL_PACKETDEFINITION_H
#define NETTOOL_PACKETDEFINITION_H

#include <QString>
#include <QDateTime>
using u_char = unsigned char;

struct PacketInfo{
    QString timeStr;
    int len;
    QString sourceIP;
    QString destIP;
    QString protocol;
    QString info; //简略信息
    QString previewHex;
    QByteArray rawData;
    QByteArray payload;
    int linkType;
};

#endif //NETTOOL_PACKETDEFINITION_H
