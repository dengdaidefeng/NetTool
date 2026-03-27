/********************************************************************************
** Form generated from reading UI file 'DeviceSelectDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DEVICESELECTDIALOG_H
#define UI_DEVICESELECTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_DeviceSelectDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QListWidget *listWidget_Devices;
    QCheckBox *cb_Promiscuous;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *DeviceSelectDialog)
    {
        if (DeviceSelectDialog->objectName().isEmpty())
            DeviceSelectDialog->setObjectName("DeviceSelectDialog");
        DeviceSelectDialog->resize(600, 400);
        QFont font;
        font.setPointSize(12);
        DeviceSelectDialog->setFont(font);
        verticalLayout = new QVBoxLayout(DeviceSelectDialog);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(DeviceSelectDialog);
        label->setObjectName("label");
        QFont font1;
        font1.setBold(true);
        label->setFont(font1);

        verticalLayout->addWidget(label);

        listWidget_Devices = new QListWidget(DeviceSelectDialog);
        listWidget_Devices->setObjectName("listWidget_Devices");
        QFont font2;
        font2.setPointSize(10);
        listWidget_Devices->setFont(font2);

        verticalLayout->addWidget(listWidget_Devices);

        cb_Promiscuous = new QCheckBox(DeviceSelectDialog);
        cb_Promiscuous->setObjectName("cb_Promiscuous");
        cb_Promiscuous->setChecked(true);

        verticalLayout->addWidget(cb_Promiscuous);

        buttonBox = new QDialogButtonBox(DeviceSelectDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(DeviceSelectDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, DeviceSelectDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, DeviceSelectDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(DeviceSelectDialog);
    } // setupUi

    void retranslateUi(QDialog *DeviceSelectDialog)
    {
        DeviceSelectDialog->setWindowTitle(QCoreApplication::translate("DeviceSelectDialog", "\351\200\211\346\213\251\346\212\223\345\214\205\346\216\245\345\217\243", nullptr));
        label->setText(QCoreApplication::translate("DeviceSelectDialog", "\350\257\267\351\200\211\346\213\251\344\270\200\344\270\252\347\275\221\347\273\234\346\216\245\345\217\243\350\277\233\350\241\214\346\215\225\350\216\267\357\274\232", nullptr));
        cb_Promiscuous->setText(QCoreApplication::translate("DeviceSelectDialog", "\345\274\200\345\220\257\346\267\267\346\235\202\346\250\241\345\274\217 (\346\215\225\350\216\267\346\211\200\346\234\211\346\265\201\347\273\217\346\225\260\346\215\256)", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DeviceSelectDialog: public Ui_DeviceSelectDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DEVICESELECTDIALOG_H
