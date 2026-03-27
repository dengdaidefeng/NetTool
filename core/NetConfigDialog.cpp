//
// Created by WIND on 2026/3/14.
//
#include "NetConfigDialog.h"
#include "../ui/ui_NetConfigDialog.h"
#include <QSettings>
#include <QDir>
#include <QMessageBox>
#include <QPushButton>

NetConfigDialog::NetConfigDialog(QWidget *parent):
    QDialog(parent),
    ui(new Ui::NetConfigDialog)
{
    ui->setupUi(this);

    loadHistory(ui->comboIP, "CommHistory/IP");
    loadHistory(ui->comboPort, "CommHistory/Port");

    QSettings settings(QDir::currentPath() + "/config.ini", QSettings::IniFormat);
    ui->comboProtocol->setCurrentText(settings.value("CommHistory/Protocol", "TCP").toString());
    ui->comboRole->setCurrentText(settings.value("CommHistory/Role", "Client (客户端)").toString());

    connect(ui->comboProtocol, &QComboBox::currentTextChanged,
            this, &NetConfigDialog::comboProtocol_curTextChanged);
    connect(ui->comboRole, &QComboBox::currentTextChanged,
            this, &NetConfigDialog::comboRole_curTextChanged);

    auto btnOK = ui->buttonBox->button(QDialogButtonBox::Ok);
    auto btnCancel = ui->buttonBox->button(QDialogButtonBox::Cancel);
    if(btnOK){
        connect(btnOK, &QPushButton::clicked, this, &NetConfigDialog::btn_accepted);
    }
    if(btnCancel){
        connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);
    }

    comboProtocol_curTextChanged(ui->comboProtocol->currentText());
}

NetConfigDialog::~NetConfigDialog() {
    delete ui;
}

NetConfig NetConfigDialog::getConfig() const {
    NetConfig cfg;
    cfg.protocol = ui->comboProtocol->currentText();
    cfg.role = ui->comboRole->currentText().split(" ").first();
    cfg.ip = ui->comboIP->currentText().trimmed();
    cfg.port = ui->comboPort->currentText().toInt();

    return cfg;
}

void NetConfigDialog::btn_accepted() {
    auto ip = ui->comboIP->currentText().trimmed();
    auto portStr = ui->comboPort->currentText().trimmed();
    auto proto = ui->comboProtocol->currentText();
    auto role = ui->comboRole->currentText();

    bool isPortValid = false;
    int port = portStr.toInt(&isPortValid);
    if(!isPortValid or port <= 0 or port > 65535){
        QMessageBox::warning(this, "错误", "端口号不合法！\n请输入 1 - 65535 之间的整数。");
        return;
    }

    if(ip.isEmpty() and role.contains("Server")){
        ip = "0.0.0.0";
    }
    else if(ip != "0.0.0.0" and ip.toLower() != "localhost" and ip != "127.0.0.1"){
        QRegularExpression ipRegex("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$");
        auto match = ipRegex.match(ip);

        if(!match.hasMatch()){
            QMessageBox::warning(this, "错误", "IP 地址格式不合法！\n请输入正确的 IPv4 地址。");
            return;
        }
    }

    saveHistory(ui->comboIP, "CommHistory/IP");
    saveHistory(ui->comboPort, "CommHistory/Port");

    QSettings settings(QDir::currentPath() + "/config.ini", QSettings::IniFormat);
    settings.setValue("CommHistory/Protocol", proto);
    settings.setValue("CommHistory/Role", role);
    settings.sync();

    this->accept();
}

void NetConfigDialog::comboProtocol_curTextChanged(const QString &protocol) {
    if (protocol == "UDP") {
        ui->comboRole->setEnabled(false);
        ui->labelRole->setEnabled(false);
        ui->comboRole->setCurrentText("");

        ui->labelIP->setText("本地绑定 IP (或留空):");
        ui->labelPort->setText("本地监听端口:");
    }
    else {
        ui->comboRole->setEnabled(true);
        ui->labelRole->setEnabled(true);

        ui->comboRole->clear();
        ui->comboRole->addItem("Client (客户端)");
        ui->comboRole->addItem("Server (服务端)");

        if (ui->comboRole->currentText().contains("Client")) {
            ui->labelIP->setText("目标服务器 IP:");
            ui->labelPort->setText("目标端口:");
        } else {
            ui->labelIP->setText("本地监听 IP:");
            ui->labelPort->setText("本地监听端口:");
        }
    }
}

void NetConfigDialog::comboRole_curTextChanged(const QString &role) {
    if (ui->comboProtocol->currentText() == "TCP") {
        if (role.contains("Client")) {
            ui->labelIP->setText("目标服务器 IP:");
            ui->labelPort->setText("目标端口:");
        } else {
            ui->labelIP->setText("本地监听 IP:");
            ui->labelPort->setText("本地监听端口:");
        }
    }
}

void NetConfigDialog::loadHistory(QComboBox *combo, const QString &key) {
    QSettings settings(QDir::currentPath() + "/config.ini", QSettings::IniFormat);
    QStringList history = settings.value(key).toStringList();

    combo->clear();
    combo->addItems(history);
    if (!history.isEmpty()) combo->setCurrentIndex(0);
}

void NetConfigDialog::saveHistory(QComboBox *combo, const QString &key) {
    QString text = combo->currentText().trimmed();
    if (text.isEmpty()) return;

    QSettings settings(QDir::currentPath() + "/config.ini", QSettings::IniFormat);
    QStringList history = settings.value(key).toStringList();
    history.removeAll(text);
    history.insert(0, text);

    while (history.size() > 10) history.removeLast();
    settings.setValue(key, history);
}
