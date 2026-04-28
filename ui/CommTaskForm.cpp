//
// Created by WIND on 2026/3/16.
//

#include "CommTaskForm.h"
#include "ui_CommTaskForm.h"
#include "../core/Utils.h"
#include <QtEndian>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <utility>
#include <QHostAddress>
#include <QDateTime>
#include <QRegularExpression>

CommTaskForm::CommTaskForm(NetConfig config, QWidget *parent) :
        QWidget(parent),
        ui(new Ui::CommTaskForm),
        netConfig(std::move(config))
{
    ui->setupUi(this);
    Utils::loadHistory(ui->comboTargetIP, "CommHistory/TargetIP");
    Utils::loadHistory(ui->comboTargetPort, "CommHistory/TargetPort");

    ui->lblProtocolValue->setText(netConfig.protocol + " " + netConfig.role);

    if (netConfig.protocol == "TCP") {
        if (netConfig.role == "Client") {
            ui->comboTargetIP->setCurrentText(netConfig.ip);
            ui->comboTargetPort->setCurrentText(QString::number(netConfig.port));

            ui->comboIP->setCurrentText("0.0.0.0 (自动分配)");
            ui->comboPort->setCurrentText("自动 (随机端口)");
            ui->comboIP->setEnabled(false);
            ui->comboPort->setEnabled(false);

            ui->btnConnectToggle->setText("连接服务器");
        }
        else if (netConfig.role == "Server") {
            ui->comboIP->setCurrentText(netConfig.ip);
            ui->comboPort->setCurrentText(QString::number(netConfig.port));

            ui->label_TargetIP->hide();
            ui->comboTargetIP->hide();
            ui->label_TargetPort->hide();
            ui->comboTargetPort->hide();

            ui->btnConnectToggle->setText("开始监听");
        }
    }
    else if (netConfig.protocol == "UDP") {
        ui->comboIP->setCurrentText(netConfig.ip);
        ui->comboPort->setCurrentText(QString::number(netConfig.port));

        ui->comboIP->setEnabled(false);
        ui->comboPort->setEnabled(false);

        ui->comboTargetIP->setCurrentText("");
        ui->comboTargetPort->setCurrentText("");

        ui->btnConnectToggle->setText("启动 UDP");
        ui->lblProtocolValue->setText("UDP (无连接)");
    }
    if (netConfig.protocol == "TCP" and netConfig.role == "Server") {
        ui->label_TargetIP->hide();
        ui->comboTargetIP->hide();
        ui->label_TargetPort->hide();
        ui->comboTargetPort->hide();
    }

    connect(ui->cbSendFile, &QCheckBox::toggled, [this](bool checked){
        ui->btnSelectFile->setEnabled(checked);
    });
    connect(ui->btnSelectFile, &QPushButton::clicked, this, &CommTaskForm::btn_selectFile);
    connect(ui->btnSend, &QPushButton::clicked, this, &CommTaskForm::btn_send);
    connect(ui->btnPauseSend, &QPushButton::clicked, this, &CommTaskForm::btn_pauseSend);
    connect(ui->btnStopSend, &QPushButton::clicked, this, &CommTaskForm::btn_stopSend);
    connect(ui->btnConnectToggle, &QPushButton::clicked, this, &CommTaskForm::btn_connect);

    connect(ui->btnPauseDisplay, &QPushButton::toggled, this, &CommTaskForm::btn_pauseDisplay);
    connect(ui->btnClearReceive, &QPushButton::clicked, this, &CommTaskForm::btn_clearReceive);

    sendTimer = new QTimer(this);
    connect(sendTimer, &QTimer::timeout, this, &CommTaskForm::sendTimeout);

    setupNetworkSignals();
    connect(tcpSocket, &QTcpSocket::bytesWritten, this, &CommTaskForm::onBytesWritten);

    speedTimer = new QTimer(this);
    connect(speedTimer, &QTimer::timeout, this, &CommTaskForm::onSpeedTimerTick);
    speedTimer->start(1000);

    reconnectTimer = new QTimer(this);
    reconnectTimer->setInterval(3000);
    connect(reconnectTimer, &QTimer::timeout, this, &CommTaskForm::doAutoReconnect);
}

CommTaskForm::~CommTaskForm() {
    if (tcpSocket) {
        tcpSocket->disconnect();
        tcpSocket->abort();
    }
    if (tcpServer) {
        tcpServer->close();
    }
    if (udpSocket) {
        udpSocket->disconnect();
        udpSocket->abort();
    }

    if (sendTimer) sendTimer->stop();
    if (speedTimer) speedTimer->stop();

    delete ui;
}

void CommTaskForm::setupNetworkSignals() {
    if(netConfig.protocol != "TCP" or netConfig.role != "Client") {
        ui->chkAutoConnect->hide();
        ui->chkAutoConnect->setChecked(false);
    }

    if (netConfig.protocol == "TCP") {
        if (netConfig.role == "Client") {
            tcpSocket = new QTcpSocket(this);
            connect(tcpSocket, &QTcpSocket::readyRead, this, &CommTaskForm::onReadyRead);

            connect(tcpSocket, &QTcpSocket::connected, this, [this]() {
                ui->textEditReceive->append("<font color='green'>[系统] 成功连接到服务器！</font>");
                ui->btnConnectToggle->setText("断开连接");
                ui->comboPort->setCurrentText(QString::number(tcpSocket->localPort()));
                //重连
                if(reconnectTimer->isActive()){
                    reconnectTimer->stop();
                    ui->textEditReceive->append("<font color='green'>[系统] 自动重连成功！</font>");
                }
            });

            connect(tcpSocket, &QTcpSocket::disconnected, this, [this]() {
                ui->comboPort->setCurrentText("自动 (随机端口)");
                //重连
                onTcpDisconnected();
            });

            connect(tcpSocket, &QTcpSocket::errorOccurred, this, [this](QAbstractSocket::SocketError) {
                ui->textEditReceive->append("<font color='red'>[错误] " + tcpSocket->errorString() + "</font>");
                ui->btnConnectToggle->setText("连接服务器");
            });
        }
        else if (netConfig.role == "Server") {
            tcpServer = new QTcpServer(this);
            connect(tcpServer, &QTcpServer::newConnection, this, [this]() {
                if (tcpSocket) {
                    tcpSocket->disconnectFromHost();
                    tcpSocket->deleteLater();
                }
                tcpSocket = tcpServer->nextPendingConnection();
                if (!tcpSocket) return;
                connect(tcpSocket, &QTcpSocket::readyRead, this, &CommTaskForm::onReadyRead);

                connect(tcpSocket, &QTcpSocket::disconnected, this, [this]() {
                    ui->textEditReceive->append("<font color='orange'>[系统] 客户端已下线。</font>");
                    tcpSocket->deleteLater();
                    tcpSocket = nullptr;
                });
                ui->textEditReceive->append(QString("<font color='green'>[系统] 新客户端上线: %1:%2</font>")
                                                    .arg(tcpSocket->peerAddress().toString())
                                                    .arg(tcpSocket->peerPort()));
            });
        }
        connect(tcpSocket, &QTcpSocket::bytesWritten, this, &CommTaskForm::onBytesWritten);
    }
    else if (netConfig.protocol == "UDP") {
        udpSocket = new QUdpSocket(this);
        connect(udpSocket, &QUdpSocket::readyRead, this, &CommTaskForm::onReadyRead);
    }
}

void CommTaskForm::btn_selectFile() {
    auto filePath = QFileDialog::getOpenFileName(
            this,
            "选择要发送的文件",
            "",//默认打开上次的目录
            "所有文件 (*.*)"
            );

    //关闭窗口
    if(filePath.isEmpty()){
        return;
    }

    selectedFilePath = filePath;

    QFileInfo fileInfo(filePath);
    auto fileName = fileInfo.fileName();

    if(fileName.size() > 20){
        fileName = fileName.left(10) + "..." + fileInfo.suffix();
    }

    ui->lblFileName->setText(fileName);
    ui->lblFileName->setToolTip(filePath);
}

void CommTaskForm::btn_send() {
    payloadSize = ui->spinPacketSize->value();

    if (ui->cbSendFile->isChecked()) {
        if (selectedFilePath.isEmpty()) {
            QMessageBox::warning(this, "提示", "请先选择要发送的文件！");
            return;
        }

        if (sendFilePtr) {
            sendFilePtr->close();
            delete sendFilePtr;
        }

        sendFilePtr = new QFile(selectedFilePath, this);
        if (!sendFilePtr->open(QIODevice::ReadOnly)) {
            QMessageBox::critical(this, "错误", "无法读取文件：" + selectedFilePath);
            return;
        }

        totalBytes = sendFilePtr->size();
        bytesWritten = 0;

        QFileInfo fileInfo(selectedFilePath);
        QString fileMeta = QString("%1:%2").arg(fileInfo.fileName()).arg(totalBytes);

        sendWithHeader(MsgType::FileHeader, fileMeta.toUtf8());

        ui->btnSend->setEnabled(false);
        ui->textEditReceive->append(QString("<font color='purple'>[系统] 准备发送文件: %1 (大小: %2 bytes)</font>")
                                            .arg(fileInfo.fileName()).arg(totalBytes));

        if (ui->cbAutoSend->isChecked()) {
            ui->btnPauseSend->setEnabled(true);
            ui->btnPauseSend->setChecked(false);
            ui->btnPauseSend->setText("暂停");
            ui->btnStopSend->setEnabled(true);

            int interval = ui->spinAutoTime->value();
            sendTimer->start(interval);
            sendTimeout();
        } else {
            sendNextFileChunk();
        }
    }
    else {
        auto textToSend = ui->textEditSend->toPlainText();
        if (textToSend.isEmpty()) {
            QMessageBox::information(this, "提示", "不能发送空数据！");
            return;
        }

        if (ui->cbSendHex->isChecked()) {
            QRegularExpression hexRegex("^[0-9a-fA-F\\s\\n\\r]+$");
            if (!hexRegex.match(textToSend).hasMatch()) {
                QMessageBox::warning(this, "错误", "您勾选了 16 进制发送，\n但输入框中包含非法的字母（如 h, l, o 等）。\n请只输入 0-9 和 A-F！");
                return;
            }

            sendBuffer = QByteArray::fromHex(textToSend.toUtf8());
        } else {
            sendBuffer = textToSend.toUtf8();
        }
        sendPosition = 0;

        if (!ui->cbAutoSend->isChecked()) {
            sendWithHeader(MsgType::TextChat, sendBuffer);

            QString timeStr = QDateTime::currentDateTime().toString("[HH:mm:ss.zzz] ");

            QString logText;
            if (ui->cbSendHex->isChecked()) {
                logText = "【HEX】 " + sendBuffer.toHex(' ').toUpper();
            } else {
                logText = textToSend;
            }

            ui->textEditReceive->append("<font color='green'>" + timeStr + "TX: </font>" + logText);
            ui->textEditSend->setFocus();
            return;
        }

        ui->btnSend->setEnabled(false);
        ui->btnPauseSend->setEnabled(true);
        ui->btnPauseSend->setChecked(false);
        ui->btnPauseSend->setText("暂停");
        ui->btnStopSend->setEnabled(true);

        int interval = ui->spinAutoTime->value();
        sendTimer->start(interval);
        sendTimeout();
    }
}

void CommTaskForm::btn_pauseSend(bool checked) {
    if (checked) {
        if (sendTimer->isActive()) {
            sendTimer->stop();
        }
        ui->btnPauseSend->setText("继续");
        ui->textEditReceive->append("<font color='orange'>[系统] 发送已暂停...</font>");
    } else {
        int interval = ui->spinAutoTime->value();
        sendTimer->start(interval);
        ui->btnPauseSend->setText("暂停");
        ui->textEditReceive->append("<font color='blue'>[系统] 发送已继续...</font>");
    }
}

void CommTaskForm::btn_stopSend() {
    if (sendTimer->isActive()) {
        sendTimer->stop();
    }

    ui->btnSend->setEnabled(true);

    ui->btnPauseSend->setEnabled(false);
    ui->btnPauseSend->setChecked(false);
    ui->btnPauseSend->setText("暂停");

    ui->btnStopSend->setEnabled(false);

    ui->textEditReceive->append("<font color='orange'>[系统] 发送已彻底停止。</font>");
}

void CommTaskForm::btn_connect() {
    if (netConfig.protocol == "TCP" and netConfig.role == "Client") {
        if (tcpSocket->state() == QAbstractSocket::UnconnectedState) {
            auto targetIp = ui->comboTargetIP->currentText().trimmed();
            auto targetPort = ui->comboTargetPort->currentText().toInt();

            if (targetIp.isEmpty() or targetPort <= 0) {
                QMessageBox::warning(this, "错误", "请输入有效的目标 IP 和端口！");
                return;
            }

            Utils::saveHistory(ui->comboTargetIP, "CommHistory/TargetIP");
            Utils::saveHistory(ui->comboTargetPort, "CommHistory/TargetPort");

            ui->textEditReceive->append(QString("<font color='blue'>[系统] 正在连接 %1:%2 ...</font>")
                                                .arg(targetIp).arg(targetPort));
            ui->btnConnectToggle->setText("连接中...");

            tcpSocket->connectToHost(targetIp, targetPort);
        }
        else {
            if(reconnectTimer->isActive()) {
                reconnectTimer->stop();
            }

            tcpSocket->disconnectFromHost();
        }
    }
    else if (netConfig.protocol == "TCP" and netConfig.role == "Server") {
        if (tcpServer->isListening()) {
            tcpServer->close();
            if (tcpSocket) tcpSocket->disconnectFromHost();

            ui->textEditReceive->append("<font color='orange'>[系统] 已停止监听。</font>");
            ui->btnConnectToggle->setText("开始监听");
        }
        else {
            if (tcpServer->listen(QHostAddress::Any, netConfig.port)) {
                ui->textEditReceive->append(QString("<font color='green'>[系统] TCP Server 启动成功，正在监听端口 %1...</font>").arg(netConfig.port));
                ui->btnConnectToggle->setText("停止监听");
            } else {
                ui->textEditReceive->append("<font color='red'>[错误] 端口被占用，启动失败！</font>");
            }
        }
    }
    else if (netConfig.protocol == "UDP") {
        if (udpSocket->state() != QAbstractSocket::BoundState) {

            if (netConfig.port > 0) {
                if (udpSocket->bind(QHostAddress::Any, netConfig.port)) {
                    ui->textEditReceive->append(QString("<font color='green'>[系统] UDP 已启动，绑定本地端口: %1</font>").arg(udpSocket->localPort()));
                    ui->comboPort->setCurrentText(QString::number(udpSocket->localPort()));
                    ui->btnConnectToggle->setText("关闭 UDP");
                } else {
                    ui->textEditReceive->append("<font color='red'>[错误] UDP 端口绑定失败，可能被占用！</font>");
                }
            } else {
                udpSocket->bind(QHostAddress::Any, 0);
                ui->textEditReceive->append(QString("<font color='green'>[系统] UDP 已启动 (系统随机分配本地端口: %1)。</font>").arg(udpSocket->localPort()));
                ui->comboPort->setCurrentText(QString::number(udpSocket->localPort()));
                ui->btnConnectToggle->setText("关闭 UDP");
            }
        }
        else {
            udpSocket->close();
            udpSocket->deleteLater();
            udpSocket = new QUdpSocket(this);
            connect(udpSocket, &QUdpSocket::readyRead, this, &CommTaskForm::onReadyRead);

            ui->textEditReceive->append("<font color='orange'>[系统] UDP 已关闭。</font>");
            ui->btnConnectToggle->setText("启动 UDP");

            if (netConfig.port == 0) {
                ui->comboPort->setCurrentText("自动 (随机端口)");
            } else {
                ui->comboPort->setCurrentText(QString::number(netConfig.port));
            }
        }
    }
}

void CommTaskForm::onTcpDisconnected() {
    ui->btnConnectToggle->setText("连接服务器");
    ui->textEditReceive->append("<font color='orange'>[系统] 与服务器的连接已断开。</font>");

    if (netConfig.protocol == "TCP" && netConfig.role == "Client" && ui->chkAutoConnect->isChecked()) {
        ui->textEditReceive->append("<font color='orange'>[系统] 3秒后尝试自动重连...</font>");
        reconnectTimer->start();
    }
}

void CommTaskForm::doAutoReconnect() {
    if (!ui->chkAutoConnect->isChecked()) {
        reconnectTimer->stop();
        ui->textEditReceive->append("<font color='orange'>[系统] 已取消自动重连。</font>");
        return;
    }

    if (tcpSocket->state() == QAbstractSocket::UnconnectedState) {
        auto targetIp = ui->comboTargetIP->currentText().trimmed();
        auto targetPort = ui->comboTargetPort->currentText().toInt();

        ui->textEditReceive->append(QString("<font color='blue'>[系统] 正在尝试重连 %1:%2 ...</font>")
                                            .arg(targetIp).arg(targetPort));
        ui->btnConnectToggle->setText("重连中...");

        tcpSocket->connectToHost(targetIp, targetPort);
    }
}

void CommTaskForm::onBytesWritten(qint64 bytes) {
    if (!sendFilePtr) return;

    if (sendTimer->isActive()) return;

    sendNextFileChunk();
}

void CommTaskForm::sendNextFileChunk()
{
    if (!sendFilePtr or !sendFilePtr->isOpen() or (netConfig.protocol == "TCP" and !tcpSocket)) {
        return;
    }

    if (!sendFilePtr->atEnd()) {
        QByteArray chunk = sendFilePtr->read(payloadSize);

        sendWithHeader(MsgType::FileData, chunk);
    }

    if (bytesWritten >= totalBytes) {
        sendFilePtr->close();
        delete sendFilePtr;
        sendFilePtr = nullptr;

        ui->btnSend->setEnabled(true);
        QMessageBox::information(this, "成功", "文件发送完毕！");

        ui->textEditReceive->append("<font color='green'>[系统] 文件极速发送成功，共 " + QString::number(totalBytes) + " 字节。</font>");
    }
}

void CommTaskForm::onReadyRead(){
    QByteArray data;

    if (netConfig.protocol == "TCP" and tcpSocket) {
        data = tcpSocket->readAll();
        if (!data.isEmpty()) {
            currentBytesReceived += data.size();
            totalRecvPackets++;
            recvBuffer.append(data);
        }
    }
    else if (netConfig.protocol == "UDP" and udpSocket) {
        while (udpSocket->hasPendingDatagrams()) {
            data.resize(udpSocket->pendingDatagramSize());
            QHostAddress senderIP;
            quint16 senderPort;
            udpSocket->readDatagram(data.data(), data.size(), &senderIP, &senderPort);

            currentBytesReceived += data.size();
            totalRecvPackets++;
            recvBuffer.append(data);
        }
    }

    if (recvBuffer.isEmpty()) return;

    while (true) {
        if (!hasHeader) {
            if (recvBuffer.size() < sizeof(TransferHeader)) {
                break;
            }

            const auto *header = (const TransferHeader*)recvBuffer.constData();

            auto magic = qFromBigEndian<uint32_t>(header->magic);
            if (magic != 0x43554954) {
                recvBuffer.remove(0, 1);
                continue;
            }

            currentMsgType = (MsgType)header->msgType;
            currentSequence = qFromBigEndian<uint32_t>(header->sequence);
            currentPayloadLen = qFromBigEndian<uint32_t>(header->payloadLen);

            if (netConfig.protocol == "UDP") {
                if (currentSequence > expectedRecvSeq) {
                    totalLostPackets += (currentSequence - expectedRecvSeq);
                }
                expectedRecvSeq = currentSequence + 1;
            }

            recvBuffer.remove(0, sizeof(TransferHeader));
            hasHeader = true;
        }

        if (hasHeader) {
            if (recvBuffer.size() < currentPayloadLen) {
                break;
            }

            QByteArray payload = recvBuffer.left(currentPayloadLen);
            recvBuffer.remove(0, currentPayloadLen);

            if (currentMsgType == MsgType::TextChat and !payload.isEmpty()) {
                emit payloadCaptured(payload);
            }

            if (currentMsgType == MsgType::TextChat) {
                if (!isPauseDisplay) {
                    QString timeStr = QDateTime::currentDateTime().toString("[HH:mm:ss.zzz] ");
                    ui->textEditReceive->append("<font color='blue'>" + timeStr + "RX: </font>" + QString::fromUtf8(payload));
                }
            }
            else if (currentMsgType == MsgType::FileHeader) {
                QString fileMeta = QString::fromUtf8(payload);
                QStringList parts = fileMeta.split(":");
                if (parts.size() == 2) {
                    QString fileName = parts[0];
                    expectedFileSize = parts[1].toLongLong();
                    currentRecvFileSize = 0;
                    isFileTransferring = true;

                    QString savePath = QDir::currentPath() + "/recv_" + fileName;
                    recvFile = new QFile(savePath, this);

                    if (recvFile->open(QIODevice::WriteOnly)) {
                        ui->textEditReceive->append(QString("<font color='purple'>[系统] 对方发送文件: %1 (大小: %2 bytes)...</font>")
                                                            .arg(fileName).arg(expectedFileSize));
                    } else {
                        ui->textEditReceive->append("<font color='red'>[错误] 无法创建接收文件！</font>");
                        isFileTransferring = false;
                    }
                }
            }
            else if (currentMsgType == MsgType::FileData) {
                if (isFileTransferring and recvFile and recvFile->isOpen()) {
                    recvFile->write(payload);
                    currentRecvFileSize += payload.size();

                    if (currentRecvFileSize >= expectedFileSize) {
                        recvFile->close();
                        delete recvFile;
                        recvFile = nullptr;
                        isFileTransferring = false;

                        ui->textEditReceive->append("<font color='green'>[系统] 🎁 文件接收完成！已保存到程序目录。</font>");
                    }
                }
            }

            hasHeader = false;
        }
    }
}

void CommTaskForm::btn_pauseDisplay(bool checked) {
    isPauseDisplay = checked;

    if(checked){
        ui->btnPauseDisplay->setText("恢复显示");
    }
    else{
        ui->btnPauseDisplay->setText("暂停显示");
    }
}

void CommTaskForm::btn_clearReceive() {
    ui->textEditReceive->clear();
}

QString CommTaskForm::formatReceivedData(const QByteArray &data) {
    auto text = QString::fromUtf8(data);

    for(int i = 0; i < text.length(); ++i){
        auto c = text.at(i);
        if(!c.isPrint() and c!='\r' and c!='\n' and c!='\t'){
            return "【HEX】 " + data.toHex(' ').toUpper();
        }
    }
    return text;
}

void CommTaskForm::sendTimeout() {
    if (ui->cbSendFile->isChecked()) {
        if (sendFilePtr and sendFilePtr->isOpen() and !sendFilePtr->atEnd()) {
            QByteArray chunk = sendFilePtr->read(payloadSize);

            sendWithHeader(MsgType::FileData, chunk);
        }

        if (sendFilePtr and sendFilePtr->atEnd()) {
            sendTimer->stop();
            sendFilePtr->close();
            delete sendFilePtr;
            sendFilePtr = nullptr;

            ui->btnSend->setEnabled(true);
            ui->btnStopSend->setEnabled(false);
            ui->btnPauseSend->setEnabled(false);
            ui->textEditReceive->append("<font color='green'>[系统] 文件定时发送完毕！</font>");
        }
    }
    else {
        auto chunk = sendBuffer.mid(sendPosition, payloadSize);

        sendWithHeader(MsgType::TextChat, chunk);

        auto timeStr = QDateTime::currentDateTime().toString("[HH:mm:ss.zzz] ");
        auto logText = ui->cbSendHex->isChecked() ? "【HEX】 " + chunk.toHex(' ').toUpper() : QString::fromUtf8(chunk);
        ui->textEditReceive->append("<font color='green'>" + timeStr + "TX: </font>" + logText);

        sendPosition += chunk.size();

        if (sendPosition >= sendBuffer.size()) {
            btn_stopSend();
            ui->textEditReceive->append("<font color='green'>[系统] 文本分块发送完毕。</font>");
        }
    }
}

void CommTaskForm::sendDataBlock(const QByteArray &data) {
    if (data.isEmpty()) return;

    auto timeStr = QDateTime::currentDateTime().toString("[HH:mm:ss.zzz] ");
    QString logText;
    if (ui->cbSendHex and ui->cbSendHex->isChecked()) {
        logText = "【HEX】" + data.toHex(' ').toUpper();
    } else {
        logText = QString::fromUtf8(data);
    }

    if (netConfig.protocol == "TCP") {
        if (tcpSocket and tcpSocket->state() == QAbstractSocket::ConnectedState) {
            tcpSocket->write(data);
            ui->textEditReceive->append("<font color='green'>" + timeStr + "TX: </font>" + logText);
        }
        else {
            QMessageBox::warning(this, "错误", "TCP 未连接，无法发送数据！\n请先点击左下角的【连接/断开】按钮。");
            btn_stopSend();
        }
    }
    else if (netConfig.protocol == "UDP") {
        if (udpSocket) {
            auto targetIpStr = ui->comboTargetIP->currentText().trimmed();
            auto targetPort = ui->comboTargetPort->currentText().toInt();

            if (targetIpStr.isEmpty() or targetPort <= 0 or targetPort > 65535) {
                QMessageBox::warning(this, "错误", "UDP 发送失败！\n请先在左侧面板填写有效的【目标 IP】和【目标端口】。");
                btn_stopSend();
                return;
            }

            Utils::saveHistory(ui->comboTargetIP, "CommHistory/TargetIP");
            Utils::saveHistory(ui->comboTargetPort, "CommHistory/TargetPort");

            QHostAddress targetAddr(targetIpStr);
            udpSocket->writeDatagram(data, targetAddr, targetPort);
            ui->textEditReceive->append("<font color='green'>" + timeStr + "TX (UDP): </font>" + logText);
        }
        else {
            QMessageBox::warning(this, "错误", "UDP Socket 未初始化！");
            btn_stopSend();
        }
    }
}

void CommTaskForm::onSpeedTimerTick() {
    qint64 sendDelta = currentBytesWritten - lastBytesWritten;
    qint64 recvDelta = currentBytesReceived - lastBytesReceived;

    lastBytesWritten = currentBytesWritten;
    lastBytesReceived = currentBytesReceived;

    double sendSpeedMBps = (double)sendDelta / 1048576.0;
    double recvSpeedMBps = (double)recvDelta / 1048576.0;

    double lossRate = 0.0;
    if (totalRecvPackets + totalLostPackets > 0) {
        lossRate = (double)totalLostPackets / (totalRecvPackets + totalLostPackets) * 100.0;
    }

    // TODO: 以后你可以把这些数据更新到 UI 的状态栏或者 Label 上
    //ui->lblSpeed->setText(QString("↑ %1 MB/s  ↓ %2 MB/s  丢包率: %3%").arg(sendSpeedMBps, 0, 'f', 2).arg(recvSpeedMBps, 0, 'f', 2).arg(lossRate, 0, 'f', 2));

    if (sendDelta > 0 or recvDelta > 0) {
        qDebug() << QString("🚀 [测速] 发送: %1 MB/s | 接收: %2 MB/s | 丢包率: %3%").arg(sendSpeedMBps, 0, 'f', 2).arg(recvSpeedMBps, 0, 'f', 2).arg(lossRate, 0, 'f', 2);
    }
}

void CommTaskForm::sendWithHeader(MsgType type, const QByteArray &payload) {
    TransferHeader header;
    header.magic = qToBigEndian<uint32_t>(0x43554954);
    header.msgType = (uint8_t)type;
    header.sequence = qToBigEndian<uint32_t>(sendSequence++);
    header.payloadLen = qToBigEndian<uint32_t>(payload.size());

    //拼接成一个完整的数据包: [头13字节] + [数据]
    QByteArray packet;
    packet.append((const char*)&header, sizeof(TransferHeader));
    if (!payload.isEmpty()) {
        packet.append(payload);
    }

    // 扔给网卡
    if (netConfig.protocol == "TCP" and tcpSocket and tcpSocket->state() == QAbstractSocket::ConnectedState) {
        tcpSocket->write(packet);
        currentBytesWritten += packet.size();
    }
    else if (netConfig.protocol == "UDP" and udpSocket) {
        auto targetIpStr = ui->comboTargetIP->currentText().trimmed();
        int targetPort = ui->comboTargetPort->currentText().toInt();

        if (!targetIpStr.isEmpty() and targetPort > 0) {
            udpSocket->writeDatagram(packet, QHostAddress(targetIpStr), targetPort);
            currentBytesWritten += packet.size();
        }
    }
}
