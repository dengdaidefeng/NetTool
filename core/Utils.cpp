//
// Created by WIND on 2026/3/9.
//
#include "Utils.h"
#include <QSettings>
#include <QDir>

namespace Utils{
    QStringList packetToRowData(const PacketInfo &info) {
        QStringList colData;

        colData << info.timeStr << info.sourceIP << info.destIP
                << info.protocol << QString::number(info.len) << info.previewHex;

        return colData;
    }

    void showPacketToTable(QTableWidget *table, const QStringList &colData, const PacketInfo &info) {
        int row = table->rowCount();
        table->insertRow(row);

        for(int i = 0; i < colData.size(); i++){
            auto item = new QTableWidgetItem(colData[i]);
            item->setTextAlignment(Qt::AlignCenter);

            if (i == 0) {
                item->setData(Qt::UserRole, info.rawData);
            }
            else if (i == 1) {
                item->setData(Qt::UserRole, info.linkType);
            }
            else if (i == 2) {
                item->setData(Qt::UserRole, info.payload);
            }

            table->setItem(row, i ,item);
        }
    }

    void loadHistory(QComboBox *combo, const QString &key) {
        QSettings settings(QDir::currentPath() + "/config.ini", QSettings::IniFormat);
        QStringList history = settings.value(key).toStringList();

        combo->clear();
        combo->addItems(history);
        combo->setCurrentIndex(-1);
    }

    void saveHistory(QComboBox *combo, const QString &key) {
        QString text = combo->currentText().trimmed();
        if (text.isEmpty()) return;

        QSettings settings(QDir::currentPath() + "/config.ini", QSettings::IniFormat);
        QStringList history = settings.value(key).toStringList();

        history.removeAll(text);
        history.insert(0, text);
        if (history.size() > 10) history.removeLast();

        settings.setValue(key, history);

        combo->clear();
        combo->addItems(history);
        combo->setCurrentText(text);
    }
}
