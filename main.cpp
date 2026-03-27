//
// Created by WIND on 2026/1/8.
//
#include "core/mainwindow.h"
#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
#ifdef Q_OS_LINUX
    qputenv("QT_SCALE_FACTOR", "1.5");
    qputenv("QT_STYLE_OVERRIDE","Fusion");
#endif

    QApplication a(argc, argv);

    QFont font = a.font();
    font.setPointSize(10);
    a.setFont(font);

    MainWindow w;
    w.show();

    return a.exec();
}