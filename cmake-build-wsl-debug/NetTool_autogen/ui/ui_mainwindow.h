/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *capture;
    QAction *actionTcpUdp;
    QAction *actionMonitorSettings;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget_Main;
    QMenuBar *menubar;
    QMenu *menu_DataSource;
    QMenu *menu_Settings;
    QStatusBar *statusbar;
    QDockWidget *dockWidget_Monitor;
    QWidget *dockWidgetContents;
    QVBoxLayout *verticalLayout_2;
    QTableWidget *tableWidget_GlobalParams;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1200, 800);
        QFont font;
        font.setFamilies({QString::fromUtf8("Microsoft YaHei UI")});
        font.setPointSize(10);
        MainWindow->setFont(font);
        capture = new QAction(MainWindow);
        capture->setObjectName("capture");
        actionTcpUdp = new QAction(MainWindow);
        actionTcpUdp->setObjectName("actionTcpUdp");
        actionMonitorSettings = new QAction(MainWindow);
        actionMonitorSettings->setObjectName("actionMonitorSettings");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        tabWidget_Main = new QTabWidget(centralwidget);
        tabWidget_Main->setObjectName("tabWidget_Main");
        tabWidget_Main->setTabsClosable(true);
        tabWidget_Main->setMovable(true);

        verticalLayout->addWidget(tabWidget_Main);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1200, 23));
        menu_DataSource = new QMenu(menubar);
        menu_DataSource->setObjectName("menu_DataSource");
        menu_Settings = new QMenu(menubar);
        menu_Settings->setObjectName("menu_Settings");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);
        dockWidget_Monitor = new QDockWidget(MainWindow);
        dockWidget_Monitor->setObjectName("dockWidget_Monitor");
        dockWidgetContents = new QWidget();
        dockWidgetContents->setObjectName("dockWidgetContents");
        verticalLayout_2 = new QVBoxLayout(dockWidgetContents);
        verticalLayout_2->setObjectName("verticalLayout_2");
        tableWidget_GlobalParams = new QTableWidget(dockWidgetContents);
        if (tableWidget_GlobalParams->columnCount() < 2)
            tableWidget_GlobalParams->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableWidget_GlobalParams->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableWidget_GlobalParams->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        tableWidget_GlobalParams->setObjectName("tableWidget_GlobalParams");

        verticalLayout_2->addWidget(tableWidget_GlobalParams);

        dockWidget_Monitor->setWidget(dockWidgetContents);
        MainWindow->addDockWidget(Qt::RightDockWidgetArea, dockWidget_Monitor);

        menubar->addAction(menu_DataSource->menuAction());
        menubar->addAction(menu_Settings->menuAction());
        menu_DataSource->addAction(actionTcpUdp);
        menu_DataSource->addAction(capture);
        menu_Settings->addAction(actionMonitorSettings);

        retranslateUi(MainWindow);

        tabWidget_Main->setCurrentIndex(-1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\351\200\232\344\277\241\345\267\245\345\205\267", nullptr));
        capture->setText(QCoreApplication::translate("MainWindow", "\346\226\260\345\273\272\346\212\223\345\214\205\344\273\273\345\212\241", nullptr));
#if QT_CONFIG(shortcut)
        capture->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+N", nullptr));
#endif // QT_CONFIG(shortcut)
        actionTcpUdp->setText(QCoreApplication::translate("MainWindow", "\346\226\260\345\273\272 TCP/UDP \351\200\232\344\277\241", nullptr));
#if QT_CONFIG(shortcut)
        actionTcpUdp->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+T", nullptr));
#endif // QT_CONFIG(shortcut)
        actionMonitorSettings->setText(QCoreApplication::translate("MainWindow", "\347\233\221\346\216\247\345\217\202\346\225\260\347\256\241\347\220\206", nullptr));
#if QT_CONFIG(shortcut)
        actionMonitorSettings->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+M", nullptr));
#endif // QT_CONFIG(shortcut)
        menu_DataSource->setTitle(QCoreApplication::translate("MainWindow", "\346\225\260\346\215\256\346\272\220", nullptr));
        menu_Settings->setTitle(QCoreApplication::translate("MainWindow", "\350\256\276\347\275\256", nullptr));
        dockWidget_Monitor->setWindowTitle(QCoreApplication::translate("MainWindow", "\345\205\250\345\261\200\347\233\221\346\216\247\345\217\202\346\225\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableWidget_GlobalParams->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "\345\217\202\346\225\260\345\220\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableWidget_GlobalParams->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "\345\200\274", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
