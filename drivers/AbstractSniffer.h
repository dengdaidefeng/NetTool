//
// Created by WIND on 2026/1/11.
//

#ifndef NETTOOL_ABSTRACTSNIFFER_H
#define NETTOOL_ABSTRACTSNIFFER_H

#include <QString>
#include <QObject>
#include <QList>
using u_char=unsigned char;

//存储网卡信息
struct NetworkInterface{
    QString name;//网卡在系统中的名字
    QString description;//网卡展示出来的名字
    QString ip;
};

class AbstractSniffer: public QObject{
Q_OBJECT

public:
    explicit AbstractSniffer(QObject *parent=nullptr): QObject(parent){}
    ~AbstractSniffer() override= default;

    virtual QList<NetworkInterface> getAllDevices()=0;
    virtual bool openDevice(const QString &deviceName)=0;
    virtual void startCapture()=0;
    virtual void stopCapture()=0;
    virtual void closeDevice()=0;

signals:
    //抓到包时发送数据
    void packetCaptured(const u_char *rawData, int len, int linkType);
};
#endif //NETTOOL_ABSTRACTSNIFFER_H
