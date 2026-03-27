#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "../drivers/SnifferFactory.h"
#include "PacketProcessor.h"
#include "MonitorRule.h"

QT_BEGIN_NAMESPACE
namespace Ui {class MainWindow;}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT // 必须要有这个宏，才能使用信号和槽

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    QList<MonitorRule> getGlobalRules() const {
        return globalMonitorRules;
    }

private slots:
    void dlg_capture();
    void onTabCloseRequested(int idx);
    void onActionTcpIpTriggered();
    void onActionMonitorSettingsTriggered();
    void onPayloadCaptured(const QByteArray &payload);

private:
    Ui::MainWindow *ui;
    AbstractSniffer *sniffer = nullptr;
    PacketProcessor *processor = nullptr;
    QList<MonitorRule> globalMonitorRules;

    void init();
};
#endif // MAINWINDOW_H