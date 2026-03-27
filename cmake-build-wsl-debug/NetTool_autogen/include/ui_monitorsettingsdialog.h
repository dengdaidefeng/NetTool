/********************************************************************************
** Form generated from reading UI file 'monitorsettingsdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MONITORSETTINGSDIALOG_H
#define UI_MONITORSETTINGSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_MonitorSettingsDialog
{
public:
    QVBoxLayout *verticalLayout_Main;
    QGridLayout *gridLayout_Editor;
    QLabel *label_Name;
    QLineEdit *leParamName;
    QLabel *label_FrameId;
    QComboBox *comboFrameId;
    QLabel *label_DataType;
    QComboBox *comboDataType;
    QLabel *label_ByteStart;
    QSpinBox *spinByteStart;
    QLabel *label_BitOffset;
    QSpinBox *spinBitOffset;
    QLabel *label_BitLength;
    QHBoxLayout *horizontalLayout_BitLen;
    QSpinBox *spinBitLength;
    QLabel *label_BitUnit;
    QLabel *label_OutType;
    QComboBox *comboOutType;
    QGroupBox *groupBox_Math;
    QHBoxLayout *horizontalLayout_Math;
    QTableWidget *tableMathOps;
    QVBoxLayout *verticalLayout_MathBtns;
    QPushButton *btnAddMath;
    QPushButton *btnDelMath;
    QPushButton *btnMoveUpMath;
    QPushButton *btnMoveDownMath;
    QSpacerItem *verticalSpacer_Math;
    QHBoxLayout *horizontalLayout_MainBtns;
    QSpacerItem *horizontalSpacer_L;
    QPushButton *btnAddParam;
    QPushButton *btnUpdateParam;
    QPushButton *btnDelParam;
    QPushButton *btnClearForm;
    QSpacerItem *horizontalSpacer_R;
    QTableWidget *tableParams;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *MonitorSettingsDialog)
    {
        if (MonitorSettingsDialog->objectName().isEmpty())
            MonitorSettingsDialog->setObjectName("MonitorSettingsDialog");
        MonitorSettingsDialog->resize(850, 650);
        QFont font;
        font.setFamilies({QString::fromUtf8("Microsoft YaHei UI")});
        font.setPointSize(10);
        MonitorSettingsDialog->setFont(font);
        verticalLayout_Main = new QVBoxLayout(MonitorSettingsDialog);
        verticalLayout_Main->setSpacing(10);
        verticalLayout_Main->setObjectName("verticalLayout_Main");
        verticalLayout_Main->setContentsMargins(15, 15, 15, 15);
        gridLayout_Editor = new QGridLayout();
        gridLayout_Editor->setObjectName("gridLayout_Editor");
        gridLayout_Editor->setHorizontalSpacing(20);
        gridLayout_Editor->setVerticalSpacing(10);
        label_Name = new QLabel(MonitorSettingsDialog);
        label_Name->setObjectName("label_Name");

        gridLayout_Editor->addWidget(label_Name, 0, 0, 1, 1);

        leParamName = new QLineEdit(MonitorSettingsDialog);
        leParamName->setObjectName("leParamName");

        gridLayout_Editor->addWidget(leParamName, 0, 1, 1, 1);

        label_FrameId = new QLabel(MonitorSettingsDialog);
        label_FrameId->setObjectName("label_FrameId");

        gridLayout_Editor->addWidget(label_FrameId, 0, 2, 1, 1);

        comboFrameId = new QComboBox(MonitorSettingsDialog);
        comboFrameId->setObjectName("comboFrameId");
        comboFrameId->setEditable(true);

        gridLayout_Editor->addWidget(comboFrameId, 0, 3, 1, 1);

        label_DataType = new QLabel(MonitorSettingsDialog);
        label_DataType->setObjectName("label_DataType");

        gridLayout_Editor->addWidget(label_DataType, 1, 0, 1, 1);

        comboDataType = new QComboBox(MonitorSettingsDialog);
        comboDataType->addItem(QString());
        comboDataType->addItem(QString());
        comboDataType->addItem(QString());
        comboDataType->addItem(QString());
        comboDataType->addItem(QString());
        comboDataType->addItem(QString());
        comboDataType->addItem(QString());
        comboDataType->setObjectName("comboDataType");

        gridLayout_Editor->addWidget(comboDataType, 1, 1, 1, 1);

        label_ByteStart = new QLabel(MonitorSettingsDialog);
        label_ByteStart->setObjectName("label_ByteStart");

        gridLayout_Editor->addWidget(label_ByteStart, 1, 2, 1, 1);

        spinByteStart = new QSpinBox(MonitorSettingsDialog);
        spinByteStart->setObjectName("spinByteStart");
        spinByteStart->setMaximum(65535);

        gridLayout_Editor->addWidget(spinByteStart, 1, 3, 1, 1);

        label_BitOffset = new QLabel(MonitorSettingsDialog);
        label_BitOffset->setObjectName("label_BitOffset");

        gridLayout_Editor->addWidget(label_BitOffset, 2, 0, 1, 1);

        spinBitOffset = new QSpinBox(MonitorSettingsDialog);
        spinBitOffset->setObjectName("spinBitOffset");
        spinBitOffset->setMaximum(7);

        gridLayout_Editor->addWidget(spinBitOffset, 2, 1, 1, 1);

        label_BitLength = new QLabel(MonitorSettingsDialog);
        label_BitLength->setObjectName("label_BitLength");

        gridLayout_Editor->addWidget(label_BitLength, 2, 2, 1, 1);

        horizontalLayout_BitLen = new QHBoxLayout();
        horizontalLayout_BitLen->setObjectName("horizontalLayout_BitLen");
        spinBitLength = new QSpinBox(MonitorSettingsDialog);
        spinBitLength->setObjectName("spinBitLength");
        spinBitLength->setMinimum(1);
        spinBitLength->setMaximum(64);
        spinBitLength->setValue(8);

        horizontalLayout_BitLen->addWidget(spinBitLength);

        label_BitUnit = new QLabel(MonitorSettingsDialog);
        label_BitUnit->setObjectName("label_BitUnit");

        horizontalLayout_BitLen->addWidget(label_BitUnit);


        gridLayout_Editor->addLayout(horizontalLayout_BitLen, 2, 3, 1, 1);

        label_OutType = new QLabel(MonitorSettingsDialog);
        label_OutType->setObjectName("label_OutType");

        gridLayout_Editor->addWidget(label_OutType, 3, 0, 1, 1);

        comboOutType = new QComboBox(MonitorSettingsDialog);
        comboOutType->addItem(QString());
        comboOutType->addItem(QString());
        comboOutType->addItem(QString());
        comboOutType->setObjectName("comboOutType");

        gridLayout_Editor->addWidget(comboOutType, 3, 1, 1, 1);


        verticalLayout_Main->addLayout(gridLayout_Editor);

        groupBox_Math = new QGroupBox(MonitorSettingsDialog);
        groupBox_Math->setObjectName("groupBox_Math");
        horizontalLayout_Math = new QHBoxLayout(groupBox_Math);
        horizontalLayout_Math->setObjectName("horizontalLayout_Math");
        tableMathOps = new QTableWidget(groupBox_Math);
        if (tableMathOps->columnCount() < 2)
            tableMathOps->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableMathOps->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableMathOps->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        tableMathOps->setObjectName("tableMathOps");
        tableMathOps->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableMathOps->horizontalHeader()->setStretchLastSection(true);

        horizontalLayout_Math->addWidget(tableMathOps);

        verticalLayout_MathBtns = new QVBoxLayout();
        verticalLayout_MathBtns->setObjectName("verticalLayout_MathBtns");
        btnAddMath = new QPushButton(groupBox_Math);
        btnAddMath->setObjectName("btnAddMath");

        verticalLayout_MathBtns->addWidget(btnAddMath);

        btnDelMath = new QPushButton(groupBox_Math);
        btnDelMath->setObjectName("btnDelMath");

        verticalLayout_MathBtns->addWidget(btnDelMath);

        btnMoveUpMath = new QPushButton(groupBox_Math);
        btnMoveUpMath->setObjectName("btnMoveUpMath");

        verticalLayout_MathBtns->addWidget(btnMoveUpMath);

        btnMoveDownMath = new QPushButton(groupBox_Math);
        btnMoveDownMath->setObjectName("btnMoveDownMath");

        verticalLayout_MathBtns->addWidget(btnMoveDownMath);

        verticalSpacer_Math = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_MathBtns->addItem(verticalSpacer_Math);


        horizontalLayout_Math->addLayout(verticalLayout_MathBtns);


        verticalLayout_Main->addWidget(groupBox_Math);

        horizontalLayout_MainBtns = new QHBoxLayout();
        horizontalLayout_MainBtns->setObjectName("horizontalLayout_MainBtns");
        horizontalSpacer_L = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_MainBtns->addItem(horizontalSpacer_L);

        btnAddParam = new QPushButton(MonitorSettingsDialog);
        btnAddParam->setObjectName("btnAddParam");

        horizontalLayout_MainBtns->addWidget(btnAddParam);

        btnUpdateParam = new QPushButton(MonitorSettingsDialog);
        btnUpdateParam->setObjectName("btnUpdateParam");

        horizontalLayout_MainBtns->addWidget(btnUpdateParam);

        btnDelParam = new QPushButton(MonitorSettingsDialog);
        btnDelParam->setObjectName("btnDelParam");

        horizontalLayout_MainBtns->addWidget(btnDelParam);

        btnClearForm = new QPushButton(MonitorSettingsDialog);
        btnClearForm->setObjectName("btnClearForm");

        horizontalLayout_MainBtns->addWidget(btnClearForm);

        horizontalSpacer_R = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_MainBtns->addItem(horizontalSpacer_R);


        verticalLayout_Main->addLayout(horizontalLayout_MainBtns);

        tableParams = new QTableWidget(MonitorSettingsDialog);
        if (tableParams->columnCount() < 6)
            tableParams->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableParams->setHorizontalHeaderItem(0, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableParams->setHorizontalHeaderItem(1, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableParams->setHorizontalHeaderItem(2, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tableParams->setHorizontalHeaderItem(3, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tableParams->setHorizontalHeaderItem(4, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tableParams->setHorizontalHeaderItem(5, __qtablewidgetitem7);
        tableParams->setObjectName("tableParams");
        tableParams->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableParams->setSelectionMode(QAbstractItemView::SingleSelection);
        tableParams->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableParams->horizontalHeader()->setStretchLastSection(true);

        verticalLayout_Main->addWidget(tableParams);

        buttonBox = new QDialogButtonBox(MonitorSettingsDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        verticalLayout_Main->addWidget(buttonBox);


        retranslateUi(MonitorSettingsDialog);

        QMetaObject::connectSlotsByName(MonitorSettingsDialog);
    } // setupUi

    void retranslateUi(QDialog *MonitorSettingsDialog)
    {
        MonitorSettingsDialog->setWindowTitle(QCoreApplication::translate("MonitorSettingsDialog", "\347\233\221\346\216\247\345\217\202\346\225\260\347\256\241\347\220\206", nullptr));
        label_Name->setText(QCoreApplication::translate("MonitorSettingsDialog", "\345\217\202\346\225\260\345\220\215\347\247\260:", nullptr));
        label_FrameId->setText(QCoreApplication::translate("MonitorSettingsDialog", "\345\217\202\346\225\260\346\211\200\345\234\250\345\270\247(Hex):", nullptr));
        label_DataType->setText(QCoreApplication::translate("MonitorSettingsDialog", "\346\225\260\346\215\256\347\261\273\345\236\213:", nullptr));
        comboDataType->setItemText(0, QCoreApplication::translate("MonitorSettingsDialog", "char", nullptr));
        comboDataType->setItemText(1, QCoreApplication::translate("MonitorSettingsDialog", "int16", nullptr));
        comboDataType->setItemText(2, QCoreApplication::translate("MonitorSettingsDialog", "uint16", nullptr));
        comboDataType->setItemText(3, QCoreApplication::translate("MonitorSettingsDialog", "int32", nullptr));
        comboDataType->setItemText(4, QCoreApplication::translate("MonitorSettingsDialog", "uint32", nullptr));
        comboDataType->setItemText(5, QCoreApplication::translate("MonitorSettingsDialog", "float", nullptr));
        comboDataType->setItemText(6, QCoreApplication::translate("MonitorSettingsDialog", "double", nullptr));

        label_ByteStart->setText(QCoreApplication::translate("MonitorSettingsDialog", "\345\255\227\350\212\202\350\265\267\345\247\213\344\275\215\347\275\256:", nullptr));
        label_BitOffset->setText(QCoreApplication::translate("MonitorSettingsDialog", "\344\275\215\345\201\217\347\247\273\351\207\217:", nullptr));
        label_BitLength->setText(QCoreApplication::translate("MonitorSettingsDialog", "\344\275\277\347\224\250\347\232\204\344\275\215\351\225\277\345\272\246:", nullptr));
        label_BitUnit->setText(QCoreApplication::translate("MonitorSettingsDialog", "\344\275\215", nullptr));
        label_OutType->setText(QCoreApplication::translate("MonitorSettingsDialog", "\350\276\223\345\207\272\346\225\260\346\215\256\347\261\273\345\236\213:", nullptr));
        comboOutType->setItemText(0, QCoreApplication::translate("MonitorSettingsDialog", "double", nullptr));
        comboOutType->setItemText(1, QCoreApplication::translate("MonitorSettingsDialog", "float", nullptr));
        comboOutType->setItemText(2, QCoreApplication::translate("MonitorSettingsDialog", "int32", nullptr));

        groupBox_Math->setTitle(QCoreApplication::translate("MonitorSettingsDialog", "\351\231\204\345\212\240\346\225\260\345\255\246\350\277\220\347\256\227 (\345\217\257\351\200\211)", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableMathOps->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MonitorSettingsDialog", "\350\277\220\347\256\227", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableMathOps->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MonitorSettingsDialog", "\346\223\215\344\275\234\346\225\260", nullptr));
        btnAddMath->setText(QCoreApplication::translate("MonitorSettingsDialog", "\346\267\273\345\212\240\350\277\220\347\256\227", nullptr));
        btnDelMath->setText(QCoreApplication::translate("MonitorSettingsDialog", "\345\210\240\351\231\244\350\277\220\347\256\227", nullptr));
        btnMoveUpMath->setText(QCoreApplication::translate("MonitorSettingsDialog", "\344\270\212\347\247\273", nullptr));
        btnMoveDownMath->setText(QCoreApplication::translate("MonitorSettingsDialog", "\344\270\213\347\247\273", nullptr));
        btnAddParam->setText(QCoreApplication::translate("MonitorSettingsDialog", "\346\267\273\345\212\240\345\210\260\345\210\227\350\241\250 \342\206\223", nullptr));
        btnUpdateParam->setText(QCoreApplication::translate("MonitorSettingsDialog", "\344\277\256\346\224\271\351\200\211\344\270\255\351\241\271", nullptr));
        btnDelParam->setText(QCoreApplication::translate("MonitorSettingsDialog", "\345\210\240\351\231\244\351\200\211\344\270\255\351\241\271", nullptr));
        btnClearForm->setText(QCoreApplication::translate("MonitorSettingsDialog", "\346\270\205\347\251\272\350\241\250\345\215\225", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableParams->horizontalHeaderItem(0);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MonitorSettingsDialog", "\345\220\215\347\247\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableParams->horizontalHeaderItem(1);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MonitorSettingsDialog", "\346\211\200\345\234\250\345\270\247", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableParams->horizontalHeaderItem(2);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("MonitorSettingsDialog", "\345\255\227\350\212\202\350\265\267\345\247\213\344\275\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tableParams->horizontalHeaderItem(3);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("MonitorSettingsDialog", "\345\217\202\346\225\260\347\261\273\345\236\213", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tableParams->horizontalHeaderItem(4);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("MonitorSettingsDialog", "\344\275\215\345\201\217\347\247\273\351\207\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tableParams->horizontalHeaderItem(5);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("MonitorSettingsDialog", "\344\275\277\347\224\250\347\232\204\344\275\215\351\225\277\345\272\246", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MonitorSettingsDialog: public Ui_MonitorSettingsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MONITORSETTINGSDIALOG_H
