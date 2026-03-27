//
// Created by WIND on 2026/3/11.
//

#ifndef NETTOOL_PACKETDETAILDIALOG_H
#define NETTOOL_PACKETDETAILDIALOG_H

#include <QDialog>
#include <QTreeWidget>

namespace Ui{
    class PacketDetailDialog;
}

class PacketDetailDialog: public QDialog{
    Q_OBJECT

public:
    explicit PacketDetailDialog(const QByteArray &rawData, int linkType, QWidget *parent = nullptr);
    ~PacketDetailDialog() override;

private:
    Ui::PacketDetailDialog *ui;
    void buildTree(const QByteArray &rawData, int linkType);
};

#endif //NETTOOL_PACKETDETAILDIALOG_H
