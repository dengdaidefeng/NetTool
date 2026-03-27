/********************************************************************************
** Form generated from reading UI file 'PacketDetailDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PACKETDETAILDIALOG_H
#define UI_PACKETDETAILDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_PacketDetailDialog
{
public:
    QVBoxLayout *verticalLayout;
    QTreeWidget *treeWidget;

    void setupUi(QDialog *PacketDetailDialog)
    {
        if (PacketDetailDialog->objectName().isEmpty())
            PacketDetailDialog->setObjectName("PacketDetailDialog");
        PacketDetailDialog->resize(600, 500);
        QFont font;
        font.setFamilies({QString::fromUtf8("Microsoft YaHei UI")});
        font.setPointSize(10);
        PacketDetailDialog->setFont(font);
        verticalLayout = new QVBoxLayout(PacketDetailDialog);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(5, 5, 5, 5);
        treeWidget = new QTreeWidget(PacketDetailDialog);
        treeWidget->setObjectName("treeWidget");
        treeWidget->setAlternatingRowColors(true);
        treeWidget->setRootIsDecorated(true);
        treeWidget->setAnimated(true);
        treeWidget->header()->setMinimumSectionSize(150);
        treeWidget->header()->setDefaultSectionSize(200);
        treeWidget->header()->setStretchLastSection(true);

        verticalLayout->addWidget(treeWidget);


        retranslateUi(PacketDetailDialog);

        QMetaObject::connectSlotsByName(PacketDetailDialog);
    } // setupUi

    void retranslateUi(QDialog *PacketDetailDialog)
    {
        PacketDetailDialog->setWindowTitle(QCoreApplication::translate("PacketDetailDialog", "\346\225\260\346\215\256\345\214\205\350\257\246\347\273\206\345\215\217\350\256\256\346\240\221", nullptr));
        QTreeWidgetItem *___qtreewidgetitem = treeWidget->headerItem();
        ___qtreewidgetitem->setText(1, QCoreApplication::translate("PacketDetailDialog", "\350\247\243\346\236\220\345\200\274", nullptr));
        ___qtreewidgetitem->setText(0, QCoreApplication::translate("PacketDetailDialog", "\345\215\217\350\256\256\345\255\227\346\256\265\345\220\215\347\247\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PacketDetailDialog: public Ui_PacketDetailDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PACKETDETAILDIALOG_H
