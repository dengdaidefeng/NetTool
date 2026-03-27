/********************************************************************************
** Form generated from reading UI file 'CaptureTaskForm.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CAPTURETASKFORM_H
#define UI_CAPTURETASKFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CaptureTaskForm
{
public:
    QVBoxLayout *verticalLayout_Main;
    QHBoxLayout *horizontalLayout_Btns;
    QPushButton *btnStart;
    QPushButton *btnStop;
    QPushButton *btnClear;
    QSpacerItem *horizontalSpacer;
    QSplitter *splitter;
    QWidget *topContainer;
    QVBoxLayout *verticalLayout_Top;
    QLabel *label_RawTitle;
    QTableWidget *tablePackets;
    QWidget *bottomContainer;
    QVBoxLayout *verticalLayout_Bottom;
    QGroupBox *grpFilter;
    QVBoxLayout *verticalLayout_Filter;
    QHBoxLayout *horizontalLayout_Protos;
    QLabel *label_Proto;
    QCheckBox *cbTcp;
    QCheckBox *cbUdp;
    QCheckBox *cbIcmp;
    QCheckBox *cbArp;
    QCheckBox *cbIpv6;
    QCheckBox *cbHttp;
    QSpacerItem *horizontalSpacer_Proto;
    QPushButton *btnFilter;
    QGridLayout *gridLayout_IP;
    QLabel *label;
    QComboBox *leSrcIp;
    QLabel *label_2;
    QComboBox *leSrcPort;
    QLabel *label_3;
    QComboBox *leDstIp;
    QLabel *label_4;
    QComboBox *leDstPort;
    QLabel *label_FilterTitle;
    QTableWidget *tableFiltered;
    QTabWidget *tabDetails;
    QWidget *tab_Params;
    QVBoxLayout *verticalLayout_Params;
    QTextEdit *textParams;
    QWidget *tab_Hex;
    QVBoxLayout *verticalLayout_Hex;
    QTextEdit *textHex;

    void setupUi(QWidget *CaptureTaskForm)
    {
        if (CaptureTaskForm->objectName().isEmpty())
            CaptureTaskForm->setObjectName("CaptureTaskForm");
        CaptureTaskForm->resize(1100, 800);
        QFont font;
        font.setFamilies({QString::fromUtf8("Microsoft YaHei UI")});
        font.setPointSize(10);
        CaptureTaskForm->setFont(font);
        verticalLayout_Main = new QVBoxLayout(CaptureTaskForm);
        verticalLayout_Main->setSpacing(10);
        verticalLayout_Main->setObjectName("verticalLayout_Main");
        verticalLayout_Main->setContentsMargins(10, 10, 10, 10);
        horizontalLayout_Btns = new QHBoxLayout();
        horizontalLayout_Btns->setObjectName("horizontalLayout_Btns");
        btnStart = new QPushButton(CaptureTaskForm);
        btnStart->setObjectName("btnStart");

        horizontalLayout_Btns->addWidget(btnStart);

        btnStop = new QPushButton(CaptureTaskForm);
        btnStop->setObjectName("btnStop");
        btnStop->setEnabled(false);

        horizontalLayout_Btns->addWidget(btnStop);

        btnClear = new QPushButton(CaptureTaskForm);
        btnClear->setObjectName("btnClear");

        horizontalLayout_Btns->addWidget(btnClear);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_Btns->addItem(horizontalSpacer);


        verticalLayout_Main->addLayout(horizontalLayout_Btns);

        splitter = new QSplitter(CaptureTaskForm);
        splitter->setObjectName("splitter");
        splitter->setOrientation(Qt::Vertical);
        topContainer = new QWidget(splitter);
        topContainer->setObjectName("topContainer");
        verticalLayout_Top = new QVBoxLayout(topContainer);
        verticalLayout_Top->setObjectName("verticalLayout_Top");
        verticalLayout_Top->setContentsMargins(0, 0, 0, 0);
        label_RawTitle = new QLabel(topContainer);
        label_RawTitle->setObjectName("label_RawTitle");
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Microsoft YaHei UI")});
        font1.setPointSize(10);
        font1.setBold(true);
        label_RawTitle->setFont(font1);

        verticalLayout_Top->addWidget(label_RawTitle);

        tablePackets = new QTableWidget(topContainer);
        if (tablePackets->columnCount() < 6)
            tablePackets->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tablePackets->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tablePackets->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tablePackets->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tablePackets->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tablePackets->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tablePackets->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        tablePackets->setObjectName("tablePackets");
        tablePackets->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tablePackets->setSelectionMode(QAbstractItemView::SingleSelection);
        tablePackets->setSelectionBehavior(QAbstractItemView::SelectRows);
        tablePackets->horizontalHeader()->setStretchLastSection(true);
        tablePackets->verticalHeader()->setVisible(false);

        verticalLayout_Top->addWidget(tablePackets);

        splitter->addWidget(topContainer);
        bottomContainer = new QWidget(splitter);
        bottomContainer->setObjectName("bottomContainer");
        verticalLayout_Bottom = new QVBoxLayout(bottomContainer);
        verticalLayout_Bottom->setObjectName("verticalLayout_Bottom");
        verticalLayout_Bottom->setContentsMargins(0, 0, 0, 0);
        grpFilter = new QGroupBox(bottomContainer);
        grpFilter->setObjectName("grpFilter");
        grpFilter->setCheckable(true);
        verticalLayout_Filter = new QVBoxLayout(grpFilter);
        verticalLayout_Filter->setObjectName("verticalLayout_Filter");
        horizontalLayout_Protos = new QHBoxLayout();
        horizontalLayout_Protos->setObjectName("horizontalLayout_Protos");
        label_Proto = new QLabel(grpFilter);
        label_Proto->setObjectName("label_Proto");
        label_Proto->setFont(font1);

        horizontalLayout_Protos->addWidget(label_Proto);

        cbTcp = new QCheckBox(grpFilter);
        cbTcp->setObjectName("cbTcp");

        horizontalLayout_Protos->addWidget(cbTcp);

        cbUdp = new QCheckBox(grpFilter);
        cbUdp->setObjectName("cbUdp");

        horizontalLayout_Protos->addWidget(cbUdp);

        cbIcmp = new QCheckBox(grpFilter);
        cbIcmp->setObjectName("cbIcmp");

        horizontalLayout_Protos->addWidget(cbIcmp);

        cbArp = new QCheckBox(grpFilter);
        cbArp->setObjectName("cbArp");

        horizontalLayout_Protos->addWidget(cbArp);

        cbIpv6 = new QCheckBox(grpFilter);
        cbIpv6->setObjectName("cbIpv6");

        horizontalLayout_Protos->addWidget(cbIpv6);

        cbHttp = new QCheckBox(grpFilter);
        cbHttp->setObjectName("cbHttp");

        horizontalLayout_Protos->addWidget(cbHttp);

        horizontalSpacer_Proto = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_Protos->addItem(horizontalSpacer_Proto);

        btnFilter = new QPushButton(grpFilter);
        btnFilter->setObjectName("btnFilter");

        horizontalLayout_Protos->addWidget(btnFilter);


        verticalLayout_Filter->addLayout(horizontalLayout_Protos);

        gridLayout_IP = new QGridLayout();
        gridLayout_IP->setObjectName("gridLayout_IP");
        label = new QLabel(grpFilter);
        label->setObjectName("label");

        gridLayout_IP->addWidget(label, 0, 0, 1, 1);

        leSrcIp = new QComboBox(grpFilter);
        leSrcIp->setObjectName("leSrcIp");
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(leSrcIp->sizePolicy().hasHeightForWidth());
        leSrcIp->setSizePolicy(sizePolicy);
        leSrcIp->setEditable(true);

        gridLayout_IP->addWidget(leSrcIp, 0, 1, 1, 1);

        label_2 = new QLabel(grpFilter);
        label_2->setObjectName("label_2");

        gridLayout_IP->addWidget(label_2, 0, 2, 1, 1);

        leSrcPort = new QComboBox(grpFilter);
        leSrcPort->setObjectName("leSrcPort");
        sizePolicy.setHeightForWidth(leSrcPort->sizePolicy().hasHeightForWidth());
        leSrcPort->setSizePolicy(sizePolicy);
        leSrcPort->setEditable(true);

        gridLayout_IP->addWidget(leSrcPort, 0, 3, 1, 1);

        label_3 = new QLabel(grpFilter);
        label_3->setObjectName("label_3");

        gridLayout_IP->addWidget(label_3, 1, 0, 1, 1);

        leDstIp = new QComboBox(grpFilter);
        leDstIp->setObjectName("leDstIp");
        sizePolicy.setHeightForWidth(leDstIp->sizePolicy().hasHeightForWidth());
        leDstIp->setSizePolicy(sizePolicy);
        leDstIp->setEditable(true);

        gridLayout_IP->addWidget(leDstIp, 1, 1, 1, 1);

        label_4 = new QLabel(grpFilter);
        label_4->setObjectName("label_4");

        gridLayout_IP->addWidget(label_4, 1, 2, 1, 1);

        leDstPort = new QComboBox(grpFilter);
        leDstPort->setObjectName("leDstPort");
        sizePolicy.setHeightForWidth(leDstPort->sizePolicy().hasHeightForWidth());
        leDstPort->setSizePolicy(sizePolicy);
        leDstPort->setEditable(true);

        gridLayout_IP->addWidget(leDstPort, 1, 3, 1, 1);


        verticalLayout_Filter->addLayout(gridLayout_IP);


        verticalLayout_Bottom->addWidget(grpFilter);

        label_FilterTitle = new QLabel(bottomContainer);
        label_FilterTitle->setObjectName("label_FilterTitle");
        label_FilterTitle->setFont(font1);

        verticalLayout_Bottom->addWidget(label_FilterTitle);

        tableFiltered = new QTableWidget(bottomContainer);
        if (tableFiltered->columnCount() < 6)
            tableFiltered->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tableFiltered->setHorizontalHeaderItem(0, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tableFiltered->setHorizontalHeaderItem(1, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        tableFiltered->setHorizontalHeaderItem(2, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        tableFiltered->setHorizontalHeaderItem(3, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        tableFiltered->setHorizontalHeaderItem(4, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        tableFiltered->setHorizontalHeaderItem(5, __qtablewidgetitem11);
        tableFiltered->setObjectName("tableFiltered");
        tableFiltered->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableFiltered->setSelectionMode(QAbstractItemView::SingleSelection);
        tableFiltered->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableFiltered->horizontalHeader()->setStretchLastSection(true);
        tableFiltered->verticalHeader()->setVisible(false);

        verticalLayout_Bottom->addWidget(tableFiltered);

        splitter->addWidget(bottomContainer);
        tabDetails = new QTabWidget(splitter);
        tabDetails->setObjectName("tabDetails");
        tab_Params = new QWidget();
        tab_Params->setObjectName("tab_Params");
        verticalLayout_Params = new QVBoxLayout(tab_Params);
        verticalLayout_Params->setObjectName("verticalLayout_Params");
        verticalLayout_Params->setContentsMargins(0, 0, 0, 0);
        textParams = new QTextEdit(tab_Params);
        textParams->setObjectName("textParams");
        textParams->setReadOnly(true);

        verticalLayout_Params->addWidget(textParams);

        tabDetails->addTab(tab_Params, QString());
        tab_Hex = new QWidget();
        tab_Hex->setObjectName("tab_Hex");
        verticalLayout_Hex = new QVBoxLayout(tab_Hex);
        verticalLayout_Hex->setObjectName("verticalLayout_Hex");
        verticalLayout_Hex->setContentsMargins(0, 0, 0, 0);
        textHex = new QTextEdit(tab_Hex);
        textHex->setObjectName("textHex");
        QFont font2;
        font2.setFamilies({QString::fromUtf8("Consolas")});
        font2.setPointSize(10);
        textHex->setFont(font2);
        textHex->setReadOnly(true);

        verticalLayout_Hex->addWidget(textHex);

        tabDetails->addTab(tab_Hex, QString());
        splitter->addWidget(tabDetails);

        verticalLayout_Main->addWidget(splitter);


        retranslateUi(CaptureTaskForm);

        tabDetails->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(CaptureTaskForm);
    } // setupUi

    void retranslateUi(QWidget *CaptureTaskForm)
    {
        CaptureTaskForm->setWindowTitle(QCoreApplication::translate("CaptureTaskForm", "\346\212\223\345\214\205\344\273\273\345\212\241\351\241\265", nullptr));
        btnStart->setText(QCoreApplication::translate("CaptureTaskForm", "\342\226\266 \345\274\200\345\247\213", nullptr));
        btnStop->setText(QCoreApplication::translate("CaptureTaskForm", "\342\217\271 \345\201\234\346\255\242", nullptr));
        btnClear->setText(QCoreApplication::translate("CaptureTaskForm", "\360\237\227\221 \346\270\205\347\251\272", nullptr));
        label_RawTitle->setText(QCoreApplication::translate("CaptureTaskForm", "\360\237\224\264 \345\256\236\346\227\266\345\216\237\345\247\213\346\225\260\346\215\256 (Raw Data)", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tablePackets->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("CaptureTaskForm", "\346\227\266\351\227\264", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tablePackets->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("CaptureTaskForm", "\346\272\220\345\234\260\345\235\200", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tablePackets->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("CaptureTaskForm", "\347\233\256\347\232\204\345\234\260\345\235\200", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tablePackets->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("CaptureTaskForm", "\345\215\217\350\256\256", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tablePackets->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("CaptureTaskForm", "\351\225\277\345\272\246", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tablePackets->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("CaptureTaskForm", "\344\277\241\346\201\257", nullptr));
        grpFilter->setTitle(QCoreApplication::translate("CaptureTaskForm", "\350\277\207\346\273\244\345\231\250 (\345\213\276\351\200\211\345\261\225\345\274\200)", nullptr));
        label_Proto->setText(QCoreApplication::translate("CaptureTaskForm", "\345\215\217\350\256\256\357\274\232", nullptr));
        cbTcp->setText(QCoreApplication::translate("CaptureTaskForm", "TCP", nullptr));
        cbUdp->setText(QCoreApplication::translate("CaptureTaskForm", "UDP", nullptr));
        cbIcmp->setText(QCoreApplication::translate("CaptureTaskForm", "ICMP", nullptr));
        cbArp->setText(QCoreApplication::translate("CaptureTaskForm", "ARP", nullptr));
        cbIpv6->setText(QCoreApplication::translate("CaptureTaskForm", "IPv6", nullptr));
        cbHttp->setText(QCoreApplication::translate("CaptureTaskForm", "HTTP/S", nullptr));
        btnFilter->setText(QCoreApplication::translate("CaptureTaskForm", "\342\254\207 \345\272\224\347\224\250\350\277\207\346\273\244", nullptr));
        label->setText(QCoreApplication::translate("CaptureTaskForm", "\346\272\220IP:", nullptr));
        label_2->setText(QCoreApplication::translate("CaptureTaskForm", "\346\272\220\347\253\257\345\217\243:", nullptr));
        label_3->setText(QCoreApplication::translate("CaptureTaskForm", "\347\233\256\346\240\207IP:", nullptr));
        label_4->setText(QCoreApplication::translate("CaptureTaskForm", "\347\233\256\346\240\207\347\253\257\345\217\243:", nullptr));
        label_FilterTitle->setText(QCoreApplication::translate("CaptureTaskForm", "\360\237\237\242 \350\277\207\346\273\244\347\273\223\346\236\234 (Filtered Data)", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tableFiltered->horizontalHeaderItem(0);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("CaptureTaskForm", "\346\227\266\351\227\264", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tableFiltered->horizontalHeaderItem(1);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("CaptureTaskForm", "\346\272\220\345\234\260\345\235\200", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = tableFiltered->horizontalHeaderItem(2);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("CaptureTaskForm", "\347\233\256\347\232\204\345\234\260\345\235\200", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = tableFiltered->horizontalHeaderItem(3);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("CaptureTaskForm", "\345\215\217\350\256\256", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = tableFiltered->horizontalHeaderItem(4);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("CaptureTaskForm", "\351\225\277\345\272\246", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = tableFiltered->horizontalHeaderItem(5);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("CaptureTaskForm", "\344\277\241\346\201\257", nullptr));
        tabDetails->setTabText(tabDetails->indexOf(tab_Params), QCoreApplication::translate("CaptureTaskForm", "\360\237\223\212 \350\247\243\346\236\220\345\217\202\346\225\260", nullptr));
        tabDetails->setTabText(tabDetails->indexOf(tab_Hex), QCoreApplication::translate("CaptureTaskForm", "\360\237\224\242 \345\215\201\345\205\255\350\277\233\345\210\266\350\247\206\345\233\276", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CaptureTaskForm: public Ui_CaptureTaskForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CAPTURETASKFORM_H
