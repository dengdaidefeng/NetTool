#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "../drivers/SnifferFactory.h"
#include "PacketProcessor.h"
#include "MonitorRule.h"
#include <QMap>
#include <QVector>
#include <QPointF>
#include <QDateTime>

QT_BEGIN_NAMESPACE
namespace Ui {class MainWindow;}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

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
    void onParamDoubleClicked(int row, int column);
    void onCaptureTaskStarted();

private:
    Ui::MainWindow *ui;
    AbstractSniffer *sniffer = nullptr;
    PacketProcessor *processor = nullptr;
    QList<MonitorRule> globalMonitorRules;

    //记录抓包开始的时间
    QDateTime captureStartTime;
    QMap<QString, QVector<QPointF>> paramHistory;

    void init();
};
#endif // MAINWINDOW_H