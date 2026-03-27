//
// Created by WIND on 2026/3/9.
//

#ifndef NETTOOL_UTILS_H
#define NETTOOL_UTILS_H

#include <QStringList>
#include <QTableWidget>
#include <QComboBox>
#include "PacketDefinition.h"

namespace Utils{
    //将info中的数据输入到要展示的属性中
    QStringList packetToRowData(const PacketInfo &info);
    //将packet展示到表格
    void showPacketToTable(QTableWidget *table, const QStringList &colData, const PacketInfo &info);
    void loadHistory(QComboBox *combo, const QString &key);
    void saveHistory(QComboBox *combo, const QString &key);
}

#endif //NETTOOL_UTILS_H
