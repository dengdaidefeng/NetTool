//
// Created by WIND on 2026/1/17.
//

#include "CaptureTaskForm.h"
#include "ui_CaptureTaskForm.h"
#include "core/Utils.h"
#include "PacketDetailDialog.h"
#include "core/MonitorRule.h"
#include "core/mainwindow.h"
#include "core/CustomFilterDialog.h"
#include <QMessageBox>
#include <QSettings>
#include <QDir>
#include <QScrollBar>
#include <QMenu>
#include <QAction>
#include <QClipboard>
#include <QApplication>

//抓包tab页面
CaptureTaskForm::CaptureTaskForm(const QString &devName, bool status, QWidget *parent) :
        QWidget(parent),
        ui(new Ui::CaptureTaskForm),
        devName(devName)
{
    ui->setupUi(this);
    init();

    sniffer = SnifferFactory::createSniffer(this);
    processor = new PacketProcessor(this);

    if(sniffer){
        connect(sniffer,&AbstractSniffer::packetCaptured,
                processor,&PacketProcessor::packetReceived);
    }
    connect(processor,&PacketProcessor::packetProcessed,
            this,&CaptureTaskForm::packetParsed);

    if(!sniffer->openDevice(devName)){
        QMessageBox::critical(this,"error","无法打开网卡："+devName);
    }
}

CaptureTaskForm::~CaptureTaskForm(){
    delete ui;
}
//连接信号槽
void CaptureTaskForm::init() {
    connect(ui->btnStart, &QPushButton::clicked,
            this, &CaptureTaskForm::btn_start);
    connect(ui->btnStop,  &QPushButton::clicked,
            this, &CaptureTaskForm::btn_stop);
    connect(ui->btnClear, &QPushButton::clicked,
            this, &CaptureTaskForm::btn_clear);
    connect(ui->btnFilter, &QPushButton::clicked,
            this, &CaptureTaskForm::btn_filter);
    //表格的右键策略
    ui->tablePackets->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->tableFiltered->setContextMenuPolicy(Qt::CustomContextMenu);

    connect(ui->tablePackets, &QTableWidget::customContextMenuRequested,
            this, &CaptureTaskForm::showContextMenu);
    connect(ui->tableFiltered, &QTableWidget::customContextMenuRequested,
            this, &CaptureTaskForm::showContextMenu);
    connect(ui->tablePackets, &QTableWidget::itemSelectionChanged,
            this, &CaptureTaskForm::setMonitorView);

    //过滤器设置
    connect(ui->grpFilter, &QGroupBox::toggled,
            [this](bool checked){
        int maxH = 30;
        if(checked){
            maxH = 3200;
        }
        ui->grpFilter->setMaximumHeight(maxH);
    });
    connect(ui->setFilter, &QPushButton::clicked,
            this, &CaptureTaskForm::btn_customFilter);
    ui->grpFilter->setChecked(true);
    //过滤器历史记录
    loadHistory(ui->leSrcIp, "History/SrcIP");
    loadHistory(ui->leSrcPort, "History/SrcPort");
    loadHistory(ui->leDstIp, "History/DestIP");
    loadHistory(ui->leDstPort, "History/DestPort");
}

void CaptureTaskForm::changeBtnStatus() {
    ui->btnStart->setEnabled(!startEnable);
    ui->btnStop->setEnabled(startEnable);
    startEnable=!startEnable;
}

void CaptureTaskForm::btn_start() {
    if(!sniffer) return;

    changeBtnStatus();
    qDebug()<<"开始抓包..."<<Qt::endl;
    sniffer->startCapture();

    emit captureStarted();
}

void CaptureTaskForm::btn_stop(){
    if(!sniffer) return;

    changeBtnStatus();
    sniffer->stopCapture();
    qDebug()<<"停止抓包...";
}

void CaptureTaskForm::btn_clear(){
    allPackets.clear();
    ui->tablePackets->setRowCount(0);
    ui->tableFiltered->setRowCount(0);
}

void CaptureTaskForm::btn_filter() {
    //保存到文件
    saveHistory(ui->leSrcIp, "History/SrcIP");
    saveHistory(ui->leSrcPort, "History/SrcPort");
    saveHistory(ui->leDstIp, "History/DestIP");
    saveHistory(ui->leDstPort, "History/DestPort");

    ui->tableFiltered->setRowCount(0);

    for(const auto &info:allPackets){
        if(checkFilter(info)){
            //过滤到展示表格中
            addPacketToTable(ui->tableFiltered, info);
        }
    }
}

void CaptureTaskForm::btn_customFilter() {
    CustomFilterDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        activeCustomRules = dialog.getActiveRules();
        btn_filter();
    }
}

void CaptureTaskForm::setMonitorView() {
    int row = ui->tablePackets->currentRow();
    if (row < 0) return;

    QByteArray rawData = ui->tablePackets->item(row, 0)->data(Qt::UserRole).toByteArray();

    ui->textHex->setText(rawData.toHex(' ').toUpper());
    ui->textParams->clear();

    QByteArray payload = ui->tablePackets->item(row, 2)->data(Qt::UserRole).toByteArray();

    if (payload.isEmpty()) {
        ui->textParams->setText("【提示】\n该数据包没有应用层载荷 (Payload长度为0)。");
        return;
    }

    auto *mainWindow = qobject_cast<MainWindow*>(this->window());
    if (!mainWindow) {
        ui->textParams->setText("【错误】\n无法获取全局配置参数。");
        return;
    }

    QList<MonitorRule> rules = mainWindow->getGlobalRules();

    if (rules.isEmpty()) {
        ui->textParams->setText("【提示】\n暂无监控规则，请点击右上角 [设置] -> [监控参数管理] 添加。");
        return;
    }

    QString resultText = "【该数据包包含的监控参数】\n\n";
    bool foundMatch = false;

    for (const MonitorRule &rule : rules) {
        double val = rule.extractAndCalculate(payload);

        if (!qIsNaN(val)) {
            QString valStr;
            if (rule.outputType == DataType::TypeFloat || rule.outputType == DataType::TypeDouble) {
                valStr = QString::number(val, 'f', 4);
            } else {
                valStr = QString::number((qint64)val);
            }

            resultText += QString("▶ %1 : %2\n").arg(rule.name, -15).arg(valStr);
            foundMatch = true;
        }
    }

    if (!foundMatch) {
        resultText += "未匹配到任何已知的监控参数规则。\n";
        resultText += "(请检查参数所在帧 ID 或起始位置是否正确)";
    }

    ui->textParams->setText(resultText);
}

void CaptureTaskForm::packetParsed(const PacketInfo &info){
    addPacketToTable(ui->tablePackets, info);
    allPackets.append(info);

    if (!info.payload.isEmpty()) {
        emit payloadCaptured(info.payload);
    }
}

void CaptureTaskForm::showContextMenu(const QPoint &pos) {
    auto *table = qobject_cast<QTableWidget*>(sender());
    if (!table) return;

    QTableWidgetItem *item = table->itemAt(pos);
    if (!item) return;

    int row = item->row();

    QMenu menu(this);
    QAction *actCopySummary = menu.addAction("📑 复制该行摘要信息");
    QAction *actCopyRawHex  = menu.addAction("📦 复制数据部分 (Hex)");
    QAction *actCopyPayload = menu.addAction("✉️ 复制应用层载荷 (Payload Hex)");
    menu.addSeparator();
    QAction *actShowDetails = menu.addAction("🔍 查看详细协议树");

    QAction *selectedAct = menu.exec(table->viewport()->mapToGlobal(pos));

    if (!selectedAct) return;

    if (selectedAct == actCopySummary) {
        QString text;
        for (int col = 0; col < table->columnCount(); ++col) {
            if (table->item(row, col)) {
                text += table->item(row, col)->text() + " \t";
            }
        }
        QApplication::clipboard()->setText(text.trimmed());
        qDebug() << "已复制摘要信息到剪贴板";
    }
    else if (selectedAct == actCopyRawHex) {
        QByteArray rawData = table->item(row, 0)->data(Qt::UserRole).toByteArray();
        if (!rawData.isEmpty()) {
            QString hexStr = rawData.toHex(' ').toUpper();
            QApplication::clipboard()->setText(hexStr);
            qDebug() << "已复制完整原始数据包，共" << rawData.size() << "字节";
        }
    }
    else if (selectedAct == actCopyPayload) {
        QByteArray payload = table->item(row, 2)->data(Qt::UserRole).toByteArray();
        if (!payload.isEmpty()) {
            QApplication::clipboard()->setText(payload.toHex(' ').toUpper());
            qDebug() << "已复制应用层载荷，共" << payload.size() << "字节";
        } else {
            QApplication::clipboard()->setText("该包没有应用层载荷");
            qDebug() << "该包没有应用层载荷";
        }
    }
    else if (selectedAct == actShowDetails) {
        QByteArray rawData = table->item(row, 0)->data(Qt::UserRole).toByteArray();
        int linkType = table->item(row, 1)->data(Qt::UserRole).toInt();

         PacketDetailDialog dialog(rawData, linkType, this);
         dialog.exec();
    }
}

void CaptureTaskForm::loadHistory(QComboBox *combo, const QString &key) {
    QString configPath = QDir::currentPath() + "/config.ini";
    QSettings settings(configPath, QSettings::IniFormat);

    auto history = settings.value(key).toStringList();

    combo->clear();
    combo->addItems(history);
    combo->setCurrentIndex(-1);
    combo->setEditable(true);
}

void CaptureTaskForm::saveHistory(QComboBox *combo, const QString &key) {
    QString text = combo->currentText().trimmed();
    if(text.isEmpty()) return;

    QString configPath = QDir::currentPath() + "/config.ini";
    QSettings settings(configPath, QSettings::IniFormat);
    auto history = settings.value(key).toStringList();

    history.removeAll(text);
    history.insert(0, text);

    if(history.size() > 10) history.removeLast();

    settings.setValue(key, history);

    combo->clear();
    combo->addItems(history);
    combo->setCurrentText(text);
}

void CaptureTaskForm::addPacketToTable(QTableWidget *table, const PacketInfo &info) {
    auto colData = Utils::packetToRowData(info);
    Utils::showPacketToTable(table, colData, info);

    if(table == ui->tablePackets){
        QScrollBar *vScrollBar = table->verticalScrollBar();
        bool isAtBottom = (vScrollBar->maximum() - vScrollBar->value() <= 1);

        if(isAtBottom){
            table->scrollToBottom();
        }
    }
}

bool CaptureTaskForm::checkFilter(const PacketInfo &info) {
    bool tcp   = ui->cbTcp->isChecked();
    bool udp   = ui->cbUdp->isChecked();
    bool icmp  = ui->cbIcmp->isChecked();
    bool arp   = ui->cbArp->isChecked();
    bool ipv6  = ui->cbIpv6->isChecked();
    bool http  = ui->cbHttp->isChecked();

    bool protocolMatch = false;

    if (!tcp and !udp and !icmp and !arp and !ipv6 and !http) {
        protocolMatch = true;
    } else {
        if (tcp   and info.protocol.contains("TCP")) protocolMatch = true;
        if (udp   and info.protocol.contains("UDP")) protocolMatch = true;
        if (icmp  and info.protocol.contains("ICMP")) protocolMatch = true;
        if (arp   and info.protocol.contains("ARP")) protocolMatch = true;
        if (ipv6  and info.protocol.contains("v6")) protocolMatch = true;
        if (http  and info.protocol.contains("HTTP")) protocolMatch = true;
    }

    if (!protocolMatch) return false;

    QString filterSrcIP = ui->leSrcIp->currentText().trimmed();
    if (!filterSrcIP.isEmpty() and !info.sourceIP.contains(filterSrcIP)) return false;

    QString filterDstIP = ui->leDstIp->currentText().trimmed();
    if (!filterDstIP.isEmpty() and !info.destIP.contains(filterDstIP)) return false;

    QString filterSrcPort = ui->leSrcPort->currentText().trimmed();
    if (!filterSrcPort.isEmpty() and !info.sourceIP.contains(":" + filterSrcPort)) return false;

    QString filterDstPort = ui->leDstPort->currentText().trimmed();
    if (!filterDstPort.isEmpty() and !info.destIP.contains(":" + filterDstPort)) return false;

    if (activeCustomRules.isEmpty()) {
        return true;
    }

    for (const FilterRule& rule : activeCustomRules) {
        QByteArray targetBytes = QByteArray::fromHex(rule.hexCode.toUtf8());
        if (targetBytes.isEmpty()) continue;

        if (info.rawData.size() < rule.offset + targetBytes.size()) {
            return false;
        }

        QByteArray actualBytes = info.rawData.mid(rule.offset, targetBytes.size());

        if (actualBytes != targetBytes) {
            return false;
        }
    }

    return true;
}
