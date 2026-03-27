//
// Created by WIND on 2026/1/12.
//

#ifndef NETTOOL_PACKETPROCESSOR_H
#define NETTOOL_PACKETPROCESSOR_H

#include <QObject>
#include "PacketDefinition.h"

class PacketProcessor: public QObject{
    Q_OBJECT

public:
    explicit PacketProcessor(QObject *parent = nullptr);
    ~PacketProcessor() override;

public slots:
    void packetReceived(const u_char *data, int len, int linkType);

signals:
    void packetProcessed(const PacketInfo &info);

private:
    static QString rawDataToHex(const u_char *data, int len);

    static void parseEthernet(const u_char *data, int len, PacketInfo &info);
    static void parseIPv4(const u_char *ipPtr, PacketInfo &info);
    static void parseIPv6(const u_char *ipPtr, PacketInfo &info);
    static void parseTransport(const u_char *transPtr, int transLen, uint8_t proto, PacketInfo &info);
    static void processParse(const u_char *data, PacketInfo &info);
};

#endif //NETTOOL_PACKETPROCESSOR_H
