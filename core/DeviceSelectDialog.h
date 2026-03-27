//
// Created by WIND on 2026/1/17.
//

#ifndef NETTOOL_DEVICESELECTDIALOG_H
#define NETTOOL_DEVICESELECTDIALOG_H

#include <QDialog>
#include "../drivers/AbstractSniffer.h"

namespace Ui{class DeviceSelectDialog;}

class DeviceSelectDialog: public QDialog{
    Q_OBJECT

public:
    explicit DeviceSelectDialog(QWidget *parent = nullptr);
    ~DeviceSelectDialog();

    QString getSelectDeviceName() const;
    QString getSelectDeviceDescription() const;
    //开始按钮的状态
    bool isPromiscuous() const;

private:
    Ui::DeviceSelectDialog *ui;
    QString selectDeviceName;
};
#endif //NETTOOL_DEVICESELECTDIALOG_H
