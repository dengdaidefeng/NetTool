//
// Created by WIND on 2026/3/14.
//

#ifndef NETTOOL_NETCONFIGDIALOG_H
#define NETTOOL_NETCONFIGDIALOG_H

#include <QDialog>
#include <QComboBox>

namespace Ui{class NetConfigDialog;}

struct NetConfig{
    QString protocol;
    QString role;
    QString ip;
    int port;
};

class NetConfigDialog: public QDialog{
    Q_OBJECT
public:
    explicit NetConfigDialog(QWidget *parent = nullptr);
    ~NetConfigDialog() override;
    NetConfig getConfig() const;

private slots:
    void btn_accepted();
    void comboProtocol_curTextChanged(const QString &protocol);
    void comboRole_curTextChanged(const QString &role);

private:
    Ui::NetConfigDialog *ui;

    static void loadHistory(QComboBox *combo, const QString &key);
    static void saveHistory(QComboBox *combo, const QString &key);
};

#endif //NETTOOL_NETCONFIGDIALOG_H
