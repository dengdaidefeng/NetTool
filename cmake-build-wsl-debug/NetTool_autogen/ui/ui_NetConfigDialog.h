/********************************************************************************
** Form generated from reading UI file 'NetConfigDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NETCONFIGDIALOG_H
#define UI_NETCONFIGDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_NetConfigDialog
{
public:
    QVBoxLayout *verticalLayout;
    QFormLayout *formLayout;
    QLabel *labelProtocol;
    QComboBox *comboProtocol;
    QLabel *labelRole;
    QComboBox *comboRole;
    QLabel *labelIP;
    QComboBox *comboIP;
    QLabel *labelPort;
    QComboBox *comboPort;
    QSpacerItem *verticalSpacer;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *NetConfigDialog)
    {
        if (NetConfigDialog->objectName().isEmpty())
            NetConfigDialog->setObjectName("NetConfigDialog");
        NetConfigDialog->resize(400, 280);
        QFont font;
        font.setFamilies({QString::fromUtf8("Microsoft YaHei UI")});
        font.setPointSize(10);
        NetConfigDialog->setFont(font);
        verticalLayout = new QVBoxLayout(NetConfigDialog);
        verticalLayout->setObjectName("verticalLayout");
        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        formLayout->setHorizontalSpacing(20);
        formLayout->setVerticalSpacing(20);
        formLayout->setContentsMargins(-1, 15, -1, 15);
        labelProtocol = new QLabel(NetConfigDialog);
        labelProtocol->setObjectName("labelProtocol");

        formLayout->setWidget(0, QFormLayout::LabelRole, labelProtocol);

        comboProtocol = new QComboBox(NetConfigDialog);
        comboProtocol->addItem(QString());
        comboProtocol->addItem(QString());
        comboProtocol->setObjectName("comboProtocol");

        formLayout->setWidget(0, QFormLayout::FieldRole, comboProtocol);

        labelRole = new QLabel(NetConfigDialog);
        labelRole->setObjectName("labelRole");

        formLayout->setWidget(1, QFormLayout::LabelRole, labelRole);

        comboRole = new QComboBox(NetConfigDialog);
        comboRole->addItem(QString());
        comboRole->addItem(QString());
        comboRole->setObjectName("comboRole");

        formLayout->setWidget(1, QFormLayout::FieldRole, comboRole);

        labelIP = new QLabel(NetConfigDialog);
        labelIP->setObjectName("labelIP");

        formLayout->setWidget(2, QFormLayout::LabelRole, labelIP);

        comboIP = new QComboBox(NetConfigDialog);
        comboIP->setObjectName("comboIP");
        comboIP->setEditable(true);

        formLayout->setWidget(2, QFormLayout::FieldRole, comboIP);

        labelPort = new QLabel(NetConfigDialog);
        labelPort->setObjectName("labelPort");

        formLayout->setWidget(3, QFormLayout::LabelRole, labelPort);

        comboPort = new QComboBox(NetConfigDialog);
        comboPort->setObjectName("comboPort");
        comboPort->setEditable(true);

        formLayout->setWidget(3, QFormLayout::FieldRole, comboPort);


        verticalLayout->addLayout(formLayout);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        buttonBox = new QDialogButtonBox(NetConfigDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(NetConfigDialog);

        QMetaObject::connectSlotsByName(NetConfigDialog);
    } // setupUi

    void retranslateUi(QDialog *NetConfigDialog)
    {
        NetConfigDialog->setWindowTitle(QCoreApplication::translate("NetConfigDialog", "TCP/IP \345\217\202\346\225\260\350\256\276\347\275\256", nullptr));
        labelProtocol->setText(QCoreApplication::translate("NetConfigDialog", "\345\215\217\350\256\256\347\261\273\345\236\213:", nullptr));
        comboProtocol->setItemText(0, QCoreApplication::translate("NetConfigDialog", "TCP", nullptr));
        comboProtocol->setItemText(1, QCoreApplication::translate("NetConfigDialog", "UDP", nullptr));

        labelRole->setText(QCoreApplication::translate("NetConfigDialog", "\345\267\245\344\275\234\346\250\241\345\274\217:", nullptr));
        comboRole->setItemText(0, QCoreApplication::translate("NetConfigDialog", "Client (\345\256\242\346\210\267\347\253\257)", nullptr));
        comboRole->setItemText(1, QCoreApplication::translate("NetConfigDialog", "Server (\346\234\215\345\212\241\347\253\257)", nullptr));

        labelIP->setText(QCoreApplication::translate("NetConfigDialog", "IP \345\234\260\345\235\200:", nullptr));
        labelPort->setText(QCoreApplication::translate("NetConfigDialog", "\347\253\257\345\217\243\345\217\267:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class NetConfigDialog: public Ui_NetConfigDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NETCONFIGDIALOG_H
