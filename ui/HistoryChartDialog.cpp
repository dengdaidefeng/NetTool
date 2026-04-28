//
// Created by WIND on 2026/4/23.
//

#include "HistoryChartDialog.h"
#include <QVBoxLayout>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

HistoryChartDialog::HistoryChartDialog(const QString &paramName, const QVector<QPointF> &historyData, QWidget *parent)
        : QDialog(parent)
{
    this->setWindowTitle(QString("历史趋势图 - %1").arg(paramName));
    this->resize(800, 500); // 默认窗口大一点，图表好看

    auto *series = new QLineSeries();
    series->setName(paramName);

    double minY = historyData.first().y();
    double maxY = historyData.first().y();
    for (const QPointF &point : historyData) {
        series->append(point);
        if (point.y() < minY) minY = point.y();
        if (point.y() > maxY) maxY = point.y();
    }

    auto *chart = new QChart();
    chart->addSeries(series);
    chart->legend()->hide();
    chart->setTitle(QString("参数 [ %1 ] 实时变化曲线").arg(paramName));
    chart->setAnimationOptions(QChart::SeriesAnimations);

    auto *axisX = new QValueAxis();
    axisX->setTitleText("时间跨度 (秒)");
    axisX->setLabelFormat("%.1f");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    // 创建 Y 轴 (数值轴)
    auto *axisY = new QValueAxis();
    axisY->setTitleText("参数值");
    axisY->setLabelFormat("%.2f");

    // 给 Y 轴上下留出 10% 的空白，避免线条贴着屏幕边缘
    double yRange = (maxY - minY == 0) ? 1.0 : (maxY - minY) * 0.1;
    axisY->setRange(minY - yRange, maxY + yRange);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    // 创建图表视图 (QChartView)
    auto *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing); // 开启抗锯齿，线条更圆润平滑

    // 鼠标左键拖拽框选来放大图表局部(右键可以重置)
    chartView->setRubberBand(QChartView::RectangleRubberBand);

    // 将视图放入弹窗的布局中
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(chartView);
    layout->setContentsMargins(10, 10, 10, 10);
    this->setLayout(layout);
}