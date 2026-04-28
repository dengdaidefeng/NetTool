//
// Created by WIND on 2026/3/16.
//

#ifndef NETTOOL_COMMTASKFORM_H
#define NETTOOL_COMMTASKFORM_H

#include <QWidget>
#include <QFile>
#include <QTcpSocket>
#include <QTcpServer>
#include <QUdpSocket>
#include <QTimer>
#include "../core/NetConfigDialog.h"
#include "../core/TransferProtocol.h"

namespace Ui{class CommTaskForm;}

class CommTaskForm: public QWidget{
    Q_OBJECT

public:
    explicit CommTaskForm(NetConfig config, QWidget *parent = nullptr);
    ~CommTaskForm() override;

signals:
    void payloadCaptured(const QByteArray &payload);
private slots:
    void btn_selectFile();
    void btn_send();
    void btn_pauseSend(bool checked);
    void btn_stopSend();
    void onBytesWritten(qint64 bytes);
    void onReadyRead();
    void btn_pauseDisplay(bool checked);
    void btn_clearReceive();
    void btn_connect();
    void sendTimeout();
    void onTcpDisconnected(); // 处理掉线
    void doAutoReconnect();   // 执行重连

    void onSpeedTimerTick();
    void sendWithHeader(MsgType type, const QByteArray &payload);

private:
    Ui::CommTaskForm *ui;
    NetConfig netConfig;

    QString selectedFilePath;
    QFile *sendFilePtr = nullptr;
    qint64 totalBytes = 0;
    qint64 bytesWritten = 0;
    qint64 payloadSize = 4096;//每次发送包的默认大小

    void sendNextFileChunk();

    QTcpSocket *tcpSocket = nullptr;
    QTcpServer *tcpServer = nullptr;
    QUdpSocket *udpSocket = nullptr;
    QTimer *reconnectTimer;   // 重连定时器

    void setupNetworkSignals();

    bool isPauseDisplay = false;

    static QString formatReceivedData(const QByteArray &data);

    QTimer *sendTimer = nullptr;
    QByteArray sendBuffer;
    int sendPosition = 0;

    void sendDataBlock(const QByteArray &data);

    uint32_t sendSequence = 0;      // 发送序列号 (每次发包递增)
    uint32_t expectedRecvSeq = 0;   // 期望收到的下一个序列号 (算丢包用)

    qint64 totalLostPackets = 0;    // 总共丢了多少个包
    qint64 totalRecvPackets = 0;    // 总共收了多少个包

    QTimer *speedTimer = nullptr;   // 1秒触发一次的测速定时器
    qint64 lastBytesWritten = 0;    // 上一秒发了多少
    qint64 lastBytesReceived = 0;   // 上一秒收了多少

    qint64 currentBytesWritten = 0; // 当前总共发了多少
    qint64 currentBytesReceived = 0;// 当前总共收了多少

    QByteArray recvBuffer;          // 解决 TCP 粘包的核心池
    bool isFileTransferring = false;// 当前是否处于“接收文件”状态
    QFile *recvFile = nullptr;      // 正在写入的本地文件
    qint64 expectedFileSize = 0;    // 期望文件总大小
    qint64 currentRecvFileSize = 0; // 目前存了多少
    bool hasHeader = false;           // 是否已解析出当前包的包头
    MsgType currentMsgType;           // 当前包的消息类型
    uint32_t currentPayloadLen = 0;   // 当前包的真实载荷长度
    uint32_t currentSequence = 0;     // 当前包的序列号
};

#endif //NETTOOL_COMMTASKFORM_H
