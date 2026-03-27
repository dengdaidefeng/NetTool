#include "mainwindow.h"
#include "../ui/ui_mainwindow.h"
#include "PacketProcessor.h"
#include "DeviceSelectDialog.h"
#include "../ui/CaptureTaskForm.h"
#include "../ui/CommTaskForm.h"
#include "NetConfigDialog.h"
#include "../ui/MonitorSettingsDialog.h"
#include <QMessageBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent)
        , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //窗口的初始大小和标题
    resize(1200, 800);
    setWindowTitle("Network Communication Tool - Based on Qt6");
    init();
}

MainWindow::~MainWindow()= default;

void MainWindow::init(){
    ui->tableWidget_GlobalParams->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget_GlobalParams->setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(ui->capture,&QAction::triggered,
            this,&MainWindow::dlg_capture);
    connect(ui->tabWidget_Main, &QTabWidget::tabCloseRequested,
            this, &MainWindow::onTabCloseRequested);
    connect(ui->actionTcpUdp, &QAction::triggered, this, &MainWindow::onActionTcpIpTriggered);

    connect(ui->actionMonitorSettings, &QAction::triggered, this, &MainWindow::onActionMonitorSettingsTriggered);
}

void MainWindow::dlg_capture() {
    DeviceSelectDialog dialog(this);

    if(dialog.exec() == QDialog::Accepted){
        auto devName = dialog.getSelectDeviceName();
        auto displayName = dialog.getSelectDeviceDescription();
        bool status = dialog.isPromiscuous();

        if(devName.isEmpty()){
            QMessageBox::warning(this,"提示","请先选择网卡！");
            return;
        }

        qDebug()<<"已选择: "<<devName<<"；混杂模式: "<<status;

        auto *tab_capture = new CaptureTaskForm(devName,status,this);
        int idx = ui->tabWidget_Main->addTab(tab_capture, displayName);
        ui->tabWidget_Main->setCurrentIndex(idx);
        connect(tab_capture, &CaptureTaskForm::payloadCaptured, this, &MainWindow::onPayloadCaptured);

        qDebug()<<"新建抓包任务："<<devName;
    }
}

void MainWindow::onTabCloseRequested(int idx) {
    auto tab = ui->tabWidget_Main->widget(idx);
    ui->tabWidget_Main->removeTab(idx);

    if(tab){
        tab->deleteLater();
    }
}

void MainWindow::onActionTcpIpTriggered() {
    NetConfigDialog dialog(this);

    if(dialog.exec() == QDialog::Accepted){
        auto cfg = dialog.getConfig();

        QString tabTitle;
        if (cfg.protocol == "UDP") {
            tabTitle = QString("UDP (%1)").arg(cfg.port);
        } else {
            tabTitle = QString("%1 %2 (%3)").arg(cfg.protocol, cfg.role, QString::number(cfg.port));
        }

        auto *newTask = new CommTaskForm(cfg, this);
        int index = ui->tabWidget_Main->addTab(newTask, tabTitle);
        connect(newTask, &CommTaskForm::payloadCaptured, this, &MainWindow::onPayloadCaptured);

        ui->tabWidget_Main->setCurrentIndex(index);
    }
}

void MainWindow::onActionMonitorSettingsTriggered() {
    MonitorSettingsDialog dialog(this);

    if (!globalMonitorRules.isEmpty()) {
        dialog.setRules(globalMonitorRules);
    }

    if (dialog.exec() == QDialog::Accepted) {
        globalMonitorRules = dialog.getRules();

        qDebug() << "监控规则配置已更新，当前共有规则数量：" << globalMonitorRules.size();

        ui->tableWidget_GlobalParams->setRowCount(0);

        // 遍历所有规则
        for (int i = 0; i < globalMonitorRules.size(); ++i) {
            const MonitorRule &rule = globalMonitorRules[i];

            // 插入新的一行
            int row = ui->tableWidget_GlobalParams->rowCount();
            ui->tableWidget_GlobalParams->insertRow(row);

            // 第0列：填入参数名 (比如 "经度")
            QTableWidgetItem *nameItem = new QTableWidgetItem(rule.name);
            nameItem->setTextAlignment(Qt::AlignCenter);
            // 顺便把整个 rule 结构体藏在第0列，以后更新数值的时候可能用得上
            QVariant var;
            var.setValue(rule);
            nameItem->setData(Qt::UserRole, var);
            ui->tableWidget_GlobalParams->setItem(row, 0, nameItem);

            // 第1列：填入默认值 (比如 "0.00" 或 "等待数据...")
            QTableWidgetItem *valItem = new QTableWidgetItem("等待数据...");
            valItem->setTextAlignment(Qt::AlignCenter);

            // 为了醒目，默认文字可以设为灰色，等真正抓到数据算出来后，再把它变成黑色或绿色
            valItem->setForeground(QBrush(Qt::gray));

            ui->tableWidget_GlobalParams->setItem(row, 1, valItem);
        }

        // 可选：让表格列宽自动填满
        ui->tableWidget_GlobalParams->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }
}

void MainWindow::onPayloadCaptured(const QByteArray &payload) {

    for (int row = 0; row < ui->tableWidget_GlobalParams->rowCount(); ++row) {
        auto var = ui->tableWidget_GlobalParams->item(row, 0)->data(Qt::UserRole);
        if (!var.isValid()) continue;

        auto rule = var.value<MonitorRule>();

        double result = rule.extractAndCalculate(payload);

        if (!qIsNaN(result)) {
            QTableWidgetItem *valItem = ui->tableWidget_GlobalParams->item(row, 1);
            if (valItem) {
                valItem->setText(QString::number(result, 'f', 4));
                valItem->setForeground(QBrush(Qt::darkGreen));

                qDebug() << "解析成功！参数:" << rule.name << " 值:" << result;
            }
        }
    }
}
//