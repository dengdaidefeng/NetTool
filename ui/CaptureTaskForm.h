//
// Created by WIND on 2026/1/17.
//

#ifndef NETTOOL_CAPTURETASKFORM_H
#define NETTOOL_CAPTURETASKFORM_H

#include <QWidget>
#include <QComboBox>
#include <QTableWidget>
#include "../drivers/SnifferFactory.h"
#include "../core/PacketProcessor.h"
#include "core/CustomFilterDialog.h"

namespace Ui{class CaptureTaskForm;}

class CaptureTaskForm: public QWidget{
    Q_OBJECT

public:
    explicit CaptureTaskForm(const QString& devName, bool status, QWidget *parent = nullptr);
    ~CaptureTaskForm() override;

    void changeBtnStatus();

signals:
    void payloadCaptured(const QByteArray &payload);
    void captureStarted();

private slots:
    void btn_start();
    void btn_stop();
    void btn_clear();
    void btn_filter();
    void btn_customFilter();
    void packetParsed(const PacketInfo &info);
    void showContextMenu(const QPoint &pos);

private:
    Ui::CaptureTaskForm *ui;
    AbstractSniffer *sniffer = nullptr;
    PacketProcessor *processor = nullptr;
    bool startEnable = true;

    QString devName;
    //抓包到的数据
    QList<PacketInfo> allPackets;

    QList<FilterRule> activeCustomRules;

    void init();
    static void saveHistory(QComboBox *combo, const QString &key);
    static void loadHistory(QComboBox *combo, const QString &key);

    void addPacketToTable(QTableWidget *table, const PacketInfo &info);
    bool checkFilter(const PacketInfo &info);

    void setMonitorView();
};

#endif //NETTOOL_CAPTURETASKFORM_H
