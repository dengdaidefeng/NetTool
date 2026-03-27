/********************************************************************************
** Form generated from reading UI file 'CommTaskForm.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_COMMTASKFORM_H
#define UI_COMMTASKFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CommTaskForm
{
public:
    QHBoxLayout *horizontalLayout_Main;
    QGroupBox *grpConfig;
    QFormLayout *formLayout;
    QLabel *label_Protocol;
    QLabel *lblProtocolValue;
    QLabel *label_IP;
    QComboBox *comboIP;
    QLabel *label_Port;
    QComboBox *comboPort;
    QLabel *label_TargetIP;
    QComboBox *comboTargetIP;
    QLabel *label_TargetPort;
    QComboBox *comboTargetPort;
    QPushButton *btnConnectToggle;
    QSplitter *splitterRight;
    QGroupBox *grpSend;
    QVBoxLayout *verticalLayout_Send;
    QGridLayout *gridLayout_SendOpts;
    QCheckBox *cbSendFile;
    QSpacerItem *horizontalSpacer_1;
    QCheckBox *cbAutoSend;
    QLabel *label_PacketSize;
    QPushButton *btnSelectFile;
    QSpinBox *spinAutoTime;
    QSpinBox *spinPacketSize;
    QLabel *lblFileName;
    QCheckBox *cbSendHex;
    QHBoxLayout *horizontalLayout_SendBtns;
    QPushButton *btnSend;
    QPushButton *btnPauseSend;
    QPushButton *btnStopSend;
    QTextEdit *textEditSend;
    QGroupBox *grpReceive;
    QVBoxLayout *verticalLayout_Receive;
    QHBoxLayout *horizontalLayout_RecvBtns;
    QPushButton *btnPauseDisplay;
    QPushButton *btnClearReceive;
    QTextEdit *textEditReceive;

    void setupUi(QWidget *CommTaskForm)
    {
        if (CommTaskForm->objectName().isEmpty())
            CommTaskForm->setObjectName("CommTaskForm");
        CommTaskForm->resize(1100, 700);
        QFont font;
        font.setFamilies({QString::fromUtf8("Microsoft YaHei UI")});
        font.setPointSize(10);
        CommTaskForm->setFont(font);
        horizontalLayout_Main = new QHBoxLayout(CommTaskForm);
        horizontalLayout_Main->setSpacing(10);
        horizontalLayout_Main->setObjectName("horizontalLayout_Main");
        horizontalLayout_Main->setContentsMargins(10, 10, 10, 10);
        grpConfig = new QGroupBox(CommTaskForm);
        grpConfig->setObjectName("grpConfig");
        grpConfig->setMaximumSize(QSize(280, 16777215));
        formLayout = new QFormLayout(grpConfig);
        formLayout->setObjectName("formLayout");
        formLayout->setHorizontalSpacing(10);
        formLayout->setVerticalSpacing(20);
        formLayout->setContentsMargins(-1, 20, -1, -1);
        label_Protocol = new QLabel(grpConfig);
        label_Protocol->setObjectName("label_Protocol");

        formLayout->setWidget(0, QFormLayout::LabelRole, label_Protocol);

        lblProtocolValue = new QLabel(grpConfig);
        lblProtocolValue->setObjectName("lblProtocolValue");

        formLayout->setWidget(0, QFormLayout::FieldRole, lblProtocolValue);

        label_IP = new QLabel(grpConfig);
        label_IP->setObjectName("label_IP");

        formLayout->setWidget(1, QFormLayout::LabelRole, label_IP);

        comboIP = new QComboBox(grpConfig);
        comboIP->setObjectName("comboIP");
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(comboIP->sizePolicy().hasHeightForWidth());
        comboIP->setSizePolicy(sizePolicy);
        comboIP->setEditable(true);

        formLayout->setWidget(1, QFormLayout::FieldRole, comboIP);

        label_Port = new QLabel(grpConfig);
        label_Port->setObjectName("label_Port");

        formLayout->setWidget(2, QFormLayout::LabelRole, label_Port);

        comboPort = new QComboBox(grpConfig);
        comboPort->setObjectName("comboPort");
        sizePolicy.setHeightForWidth(comboPort->sizePolicy().hasHeightForWidth());
        comboPort->setSizePolicy(sizePolicy);
        comboPort->setEditable(true);

        formLayout->setWidget(2, QFormLayout::FieldRole, comboPort);

        label_TargetIP = new QLabel(grpConfig);
        label_TargetIP->setObjectName("label_TargetIP");

        formLayout->setWidget(3, QFormLayout::LabelRole, label_TargetIP);

        comboTargetIP = new QComboBox(grpConfig);
        comboTargetIP->setObjectName("comboTargetIP");
        comboTargetIP->setEditable(true);

        formLayout->setWidget(3, QFormLayout::FieldRole, comboTargetIP);

        label_TargetPort = new QLabel(grpConfig);
        label_TargetPort->setObjectName("label_TargetPort");

        formLayout->setWidget(4, QFormLayout::LabelRole, label_TargetPort);

        comboTargetPort = new QComboBox(grpConfig);
        comboTargetPort->setObjectName("comboTargetPort");
        comboTargetPort->setEditable(true);

        formLayout->setWidget(4, QFormLayout::FieldRole, comboTargetPort);

        btnConnectToggle = new QPushButton(grpConfig);
        btnConnectToggle->setObjectName("btnConnectToggle");
        btnConnectToggle->setMinimumSize(QSize(0, 35));
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Microsoft YaHei UI")});
        font1.setPointSize(10);
        font1.setBold(true);
        btnConnectToggle->setFont(font1);

        formLayout->setWidget(5, QFormLayout::SpanningRole, btnConnectToggle);


        horizontalLayout_Main->addWidget(grpConfig);

        splitterRight = new QSplitter(CommTaskForm);
        splitterRight->setObjectName("splitterRight");
        splitterRight->setOrientation(Qt::Vertical);
        grpSend = new QGroupBox(splitterRight);
        grpSend->setObjectName("grpSend");
        verticalLayout_Send = new QVBoxLayout(grpSend);
        verticalLayout_Send->setObjectName("verticalLayout_Send");
        gridLayout_SendOpts = new QGridLayout();
        gridLayout_SendOpts->setObjectName("gridLayout_SendOpts");
        cbSendFile = new QCheckBox(grpSend);
        cbSendFile->setObjectName("cbSendFile");

        gridLayout_SendOpts->addWidget(cbSendFile, 1, 0, 1, 1);

        horizontalSpacer_1 = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_SendOpts->addItem(horizontalSpacer_1, 0, 3, 1, 1);

        cbAutoSend = new QCheckBox(grpSend);
        cbAutoSend->setObjectName("cbAutoSend");

        gridLayout_SendOpts->addWidget(cbAutoSend, 0, 0, 1, 1);

        label_PacketSize = new QLabel(grpSend);
        label_PacketSize->setObjectName("label_PacketSize");

        gridLayout_SendOpts->addWidget(label_PacketSize, 3, 0, 1, 1);

        btnSelectFile = new QPushButton(grpSend);
        btnSelectFile->setObjectName("btnSelectFile");
        btnSelectFile->setEnabled(false);

        gridLayout_SendOpts->addWidget(btnSelectFile, 1, 1, 1, 1);

        spinAutoTime = new QSpinBox(grpSend);
        spinAutoTime->setObjectName("spinAutoTime");
        spinAutoTime->setMinimum(10);
        spinAutoTime->setMaximum(999999);
        spinAutoTime->setValue(1000);

        gridLayout_SendOpts->addWidget(spinAutoTime, 0, 1, 1, 1);

        spinPacketSize = new QSpinBox(grpSend);
        spinPacketSize->setObjectName("spinPacketSize");
        spinPacketSize->setMinimum(1);
        spinPacketSize->setMaximum(1048576);
        spinPacketSize->setValue(1024);

        gridLayout_SendOpts->addWidget(spinPacketSize, 3, 1, 1, 1);

        lblFileName = new QLabel(grpSend);
        lblFileName->setObjectName("lblFileName");

        gridLayout_SendOpts->addWidget(lblFileName, 1, 2, 1, 1);

        cbSendHex = new QCheckBox(grpSend);
        cbSendHex->setObjectName("cbSendHex");

        gridLayout_SendOpts->addWidget(cbSendHex, 2, 0, 1, 1);


        verticalLayout_Send->addLayout(gridLayout_SendOpts);

        horizontalLayout_SendBtns = new QHBoxLayout();
        horizontalLayout_SendBtns->setObjectName("horizontalLayout_SendBtns");
        btnSend = new QPushButton(grpSend);
        btnSend->setObjectName("btnSend");

        horizontalLayout_SendBtns->addWidget(btnSend);

        btnPauseSend = new QPushButton(grpSend);
        btnPauseSend->setObjectName("btnPauseSend");
        btnPauseSend->setEnabled(false);
        btnPauseSend->setCheckable(true);

        horizontalLayout_SendBtns->addWidget(btnPauseSend);

        btnStopSend = new QPushButton(grpSend);
        btnStopSend->setObjectName("btnStopSend");
        btnStopSend->setEnabled(false);

        horizontalLayout_SendBtns->addWidget(btnStopSend);


        verticalLayout_Send->addLayout(horizontalLayout_SendBtns);

        textEditSend = new QTextEdit(grpSend);
        textEditSend->setObjectName("textEditSend");

        verticalLayout_Send->addWidget(textEditSend);

        splitterRight->addWidget(grpSend);
        grpReceive = new QGroupBox(splitterRight);
        grpReceive->setObjectName("grpReceive");
        verticalLayout_Receive = new QVBoxLayout(grpReceive);
        verticalLayout_Receive->setObjectName("verticalLayout_Receive");
        horizontalLayout_RecvBtns = new QHBoxLayout();
        horizontalLayout_RecvBtns->setObjectName("horizontalLayout_RecvBtns");
        btnPauseDisplay = new QPushButton(grpReceive);
        btnPauseDisplay->setObjectName("btnPauseDisplay");
        btnPauseDisplay->setCheckable(true);

        horizontalLayout_RecvBtns->addWidget(btnPauseDisplay);

        btnClearReceive = new QPushButton(grpReceive);
        btnClearReceive->setObjectName("btnClearReceive");

        horizontalLayout_RecvBtns->addWidget(btnClearReceive);


        verticalLayout_Receive->addLayout(horizontalLayout_RecvBtns);

        textEditReceive = new QTextEdit(grpReceive);
        textEditReceive->setObjectName("textEditReceive");
        textEditReceive->setReadOnly(true);

        verticalLayout_Receive->addWidget(textEditReceive);

        splitterRight->addWidget(grpReceive);

        horizontalLayout_Main->addWidget(splitterRight);


        retranslateUi(CommTaskForm);

        QMetaObject::connectSlotsByName(CommTaskForm);
    } // setupUi

    void retranslateUi(QWidget *CommTaskForm)
    {
        CommTaskForm->setWindowTitle(QCoreApplication::translate("CommTaskForm", "\351\200\232\344\277\241\344\273\273\345\212\241\351\241\265", nullptr));
        grpConfig->setTitle(QCoreApplication::translate("CommTaskForm", "\351\205\215\347\275\256\344\277\241\346\201\257", nullptr));
        label_Protocol->setText(QCoreApplication::translate("CommTaskForm", "\345\215\217\350\256\256:", nullptr));
        lblProtocolValue->setText(QCoreApplication::translate("CommTaskForm", "TCP Server", nullptr));
        label_IP->setText(QCoreApplication::translate("CommTaskForm", "\346\234\254\345\234\260IP:", nullptr));
        label_Port->setText(QCoreApplication::translate("CommTaskForm", "\346\234\254\345\234\260\347\253\257\345\217\243:", nullptr));
        label_TargetIP->setText(QCoreApplication::translate("CommTaskForm", "\347\233\256\346\240\207IP:", nullptr));
        label_TargetPort->setText(QCoreApplication::translate("CommTaskForm", "\347\233\256\346\240\207\347\253\257\345\217\243:", nullptr));
        btnConnectToggle->setText(QCoreApplication::translate("CommTaskForm", "\346\226\255\345\274\200\350\277\236\346\216\245", nullptr));
        grpSend->setTitle(QCoreApplication::translate("CommTaskForm", "\345\217\221\351\200\201\345\214\272", nullptr));
        cbSendFile->setText(QCoreApplication::translate("CommTaskForm", "\345\217\221\351\200\201\346\226\207\344\273\266", nullptr));
        cbAutoSend->setText(QCoreApplication::translate("CommTaskForm", "\350\207\252\345\212\250\345\217\221\351\200\201", nullptr));
        label_PacketSize->setText(QCoreApplication::translate("CommTaskForm", "\345\214\205\345\244\247\345\260\217:", nullptr));
        btnSelectFile->setText(QCoreApplication::translate("CommTaskForm", "\351\200\211\346\213\251\346\226\207\344\273\266", nullptr));
        spinAutoTime->setSuffix(QCoreApplication::translate("CommTaskForm", " ms", nullptr));
        spinPacketSize->setSuffix(QCoreApplication::translate("CommTaskForm", " bytes", nullptr));
        lblFileName->setText(QCoreApplication::translate("CommTaskForm", "\346\234\252\351\200\211\346\213\251\346\226\207\344\273\266", nullptr));
        cbSendHex->setText(QCoreApplication::translate("CommTaskForm", "16\350\277\233\345\210\266\345\217\221\351\200\201", nullptr));
        btnSend->setText(QCoreApplication::translate("CommTaskForm", "\345\217\221\351\200\201", nullptr));
        btnPauseSend->setText(QCoreApplication::translate("CommTaskForm", "\346\232\202\345\201\234", nullptr));
        btnStopSend->setText(QCoreApplication::translate("CommTaskForm", "\345\201\234\346\255\242", nullptr));
        textEditSend->setPlaceholderText(QCoreApplication::translate("CommTaskForm", "\345\234\250\346\255\244\350\276\223\345\205\245\350\246\201\345\217\221\351\200\201\347\232\204\346\225\260\346\215\256...", nullptr));
        grpReceive->setTitle(QCoreApplication::translate("CommTaskForm", "\346\216\245\346\224\266\345\214\272", nullptr));
        btnPauseDisplay->setText(QCoreApplication::translate("CommTaskForm", "\346\232\202\345\201\234\346\230\276\347\244\272", nullptr));
        btnClearReceive->setText(QCoreApplication::translate("CommTaskForm", "\346\270\205\347\251\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CommTaskForm: public Ui_CommTaskForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_COMMTASKFORM_H
