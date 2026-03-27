//
// Created by WIND on 2026/1/11.
//

#ifndef NETTOOL_LINUXSNIFFER_H
#define NETTOOL_LINUXSNIFFER_H
#include "AbstractSniffer.h"
#ifdef Q_OS_LINUX
#include <pcap.h>
#include <thread>
#include <atomic>

class LinuxSniffer: public AbstractSniffer{
    Q_OBJECT

public:
    LinuxSniffer(QObject *parent= nullptr);
    ~LinuxSniffer() override;

    QList<NetworkInterface> getAllDevices() override;
    bool openDevice(const QString &deviceName) override;
    void startCapture() override;
    void stopCapture() override;
    void closeDevice() override;

private:
    pcap_t *adhandle = nullptr;//操作网卡的句柄
    std::atomic<bool> isCapturing{false};
    std::thread captureThread;

    void captureLoop();
};

#endif //Q_OS_LINUX
#endif //NETTOOL_LINUXSNIFFER_H
