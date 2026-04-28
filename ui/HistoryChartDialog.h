//
// Created by WIND on 2026/4/23.
//

#ifndef NETTOOL_HISTORYCHARTDIALOG_H
#define NETTOOL_HISTORYCHARTDIALOG_H

#ifndef HISTORYCHARTDIALOG_H
#define HISTORYCHARTDIALOG_H

#include <QDialog>
#include <QVector>
#include <QPointF>

class HistoryChartDialog : public QDialog
{
Q_OBJECT
public:
    // 构造函数：传入参数名和数据点
    explicit HistoryChartDialog(const QString &paramName, const QVector<QPointF> &historyData, QWidget *parent = nullptr);
};

#endif // HISTORYCHARTDIALOG_H

#endif //NETTOOL_HISTORYCHARTDIALOG_H
