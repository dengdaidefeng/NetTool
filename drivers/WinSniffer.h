//
// Created by WIND on 2026/1/11.
//
#ifndef WINSNIFFER_H
#define WINSNIFFER_H
#include "AbstractSniffer.h"
#ifdef Q_OS_WIN

#include <pcap.h>
#include <thread>
#include <atomic>

class WinSniffer : public AbstractSniffer{
    Q_OBJECT

public:
    WinSniffer(QObject *parent= nullptr);
    ~WinSniffer() override;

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

#endif //Q_OS_WIN
#endif //WINSNIFFER_H