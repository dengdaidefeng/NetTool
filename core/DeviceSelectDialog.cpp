//
// Created by WIND on 2026/1/17.
//

#include "DeviceSelectDialog.h"
#include "../ui/ui_DeviceSelectDialog.h"
#include "../drivers/SnifferFactory.h"
#include <QMessageBox>

DeviceSelectDialog::DeviceSelectDialog(QWidget *parent):
        QDialog(parent),
        ui(new Ui::DeviceSelectDialog)
{
    ui->setupUi(this);

    AbstractSniffer *tempSniffer = SnifferFactory::createSniffer();
    if(tempSniffer){
        auto devs = tempSniffer->getAllDevices();

        for(auto &dev:devs){
            auto item = new QListWidgetItem(dev.description);
            item->setData(Qt::UserRole,dev.name);
            ui->listWidget_Devices->addItem(item);
        }
        delete tempSniffer;
    }
    else{
        QMessageBox::critical(this,"error","无法获取网卡驱动");
    }
}

DeviceSelectDialog::~DeviceSelectDialog(){
    delete ui;
}

QString DeviceSelectDialog::getSelectDeviceName() const {
    auto item = ui->listWidget_Devices->selectedItems();
    if(item.isEmpty()) return "";
    return item.first()->data(Qt::UserRole).toString();
}

QString DeviceSelectDialog::getSelectDeviceDescription() const {
    auto item = ui->listWidget_Devices->selectedItems();
    if(item.isEmpty()) return "Unknown Device";

    return item.first()->text();
}

bool DeviceSelectDialog::isPromiscuous() const {
    return ui->cb_Promiscuous->isChecked();
}
