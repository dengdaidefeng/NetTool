//
// Created by WIND on 2026/1/12.
//
#include "LinuxSniffer.h"
#ifdef Q_OS_LINUX

#include <arpa/inet.h>
#include <netinet/in.h>

#include <QDebug>

LinuxSniffer::LinuxSniffer(QObject *parent)
    : AbstractSniffer(parent){

}

LinuxSniffer::~LinuxSniffer(){
    closeDevice();
}

QList<NetworkInterface> LinuxSniffer::getAllDevices() {
    QList<NetworkInterface> devices;
    pcap_if_t *head;//设备头指针
    char errbuf[PCAP_ERRBUF_SIZE];//报错信息

    if(pcap_findalldevs(&head,errbuf) == -1){
        qDebug()<<"未找到网卡"<<errbuf;
        return devices;
    }

    for(auto d=head;d;d=d->next){
        NetworkInterface cur;
        cur.name=QString::fromUtf8(d->name);

        if(d->description){
            cur.description=QString::fromUtf8(d->description);
        }
        else{
            cur.description=cur.name;
        }

        //网卡可能有多个地址，只找一个IPv4地址就行
        for(auto a=d->addresses;a;a=a->next){
            //AF_INET=IPv4
            if(a->addr and a->addr->sa_family == AF_INET){
                auto ipv4=(sockaddr_in*)a->addr;
                auto ipStr= inet_ntoa(ipv4->sin_addr);
                cur.ip=QString::fromUtf8(ipStr);

                break;
            }
        }

        //未找到IPv4
        if(cur.ip.isEmpty()) {
            cur.ip="0.0.0.0";
        }
        devices.append(cur);
    }

    pcap_freealldevs(head);

    return devices;
}

bool LinuxSniffer::openDevice(const QString &deviceName){
    if(deviceName.isEmpty()){
        qDebug()<<"网卡设备名为空";
        return false;
    }

    if(adhandle != nullptr){
        pcap_close(adhandle);
        adhandle = nullptr;
    }
//待修改
    char errbuf[PCAP_ERRBUF_SIZE];
    adhandle = pcap_open_live(deviceName.toUtf8().constData(),
                              65536,//捕获数据包的最大长度
                              1,//混杂模式开启。0为关闭
                              1000,//超时时间，ms
                              errbuf);
    if(adhandle == nullptr){
        qDebug()<<"未能打开"<<deviceName;
        qDebug()<<"Error: "<<errbuf;
        return false;
    }

    qDebug()<<"成功打开"<<deviceName;
    return true;
}

void LinuxSniffer::startCapture(){
    if(adhandle == nullptr) return;
    if(isCapturing) return;

    isCapturing = true;
    captureThread = std::thread(&LinuxSniffer::captureLoop,this);
    captureThread.detach();//让线程后台工作
}

void LinuxSniffer::captureLoop() {
    int res,linkType;
    pcap_pkthdr *header;//数据包到达信息以及长度
    const u_char *pkt_data;//数据包首地址

    linkType = pcap_datalink(adhandle);

    while(isCapturing){
        //获取抓包状态码
        res = pcap_next_ex(adhandle,&header,&pkt_data);

        if(res == 1){
            emit packetCaptured(pkt_data,header->len, linkType);
        }
    }
}

void LinuxSniffer::stopCapture(){
    isCapturing = false;
}

void LinuxSniffer::closeDevice(){
    if(isCapturing){
        stopCapture();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    if(adhandle != nullptr){
        pcap_close(adhandle);
        adhandle = nullptr;
        qDebug()<<"成功关闭网卡";
    }
}

#endif //Q_OS_LINUX