//
// Created by WIND on 2026/3/19.
//

#include "MonitorSettingsDialog.h"
#include "ui_monitorsettingsdialog.h"
#include <QComboBox>
#include <QMessageBox>

MonitorSettingsDialog::MonitorSettingsDialog(QWidget *parent) :
        QDialog(parent),
        ui(new Ui::MonitorSettingsDialog)
{
    ui->setupUi(this);

    ui->tableMathOps->setColumnCount(2);
    ui->tableMathOps->setHorizontalHeaderLabels({"运算", "操作数"});
    ui->tableMathOps->horizontalHeader()->setStretchLastSection(true);

    ui->tableParams->setColumnCount(6);
    ui->tableParams->setHorizontalHeaderLabels({"名称", "所在帧", "字节起始位", "参数类型", "位偏移量", "使用的位长度"});
    ui->tableParams->horizontalHeader()->setStretchLastSection(true);

    connect(ui->btnAddMath, &QPushButton::clicked, this, &MonitorSettingsDialog::btn_addMath);
    connect(ui->btnDelMath, &QPushButton::clicked, this, &MonitorSettingsDialog::btn_delMath);
    connect(ui->btnMoveUpMath, &QPushButton::clicked, this, &MonitorSettingsDialog::btn_moveUpMath);
    connect(ui->btnMoveDownMath, &QPushButton::clicked, this, &MonitorSettingsDialog::btn_moveDownMath);

    connect(ui->btnAddParam, &QPushButton::clicked, this, &MonitorSettingsDialog::btn_addParam);
    connect(ui->btnUpdateParam, &QPushButton::clicked, this, &MonitorSettingsDialog::btn_updateParam);
    connect(ui->btnDelParam, &QPushButton::clicked, this, &MonitorSettingsDialog::btn_delParam);
    connect(ui->btnClearForm, &QPushButton::clicked, this, &MonitorSettingsDialog::btn_clearForm);

    connect(ui->tableParams, &QTableWidget::itemClicked, this, &MonitorSettingsDialog::onParamTableItemClicked);

    QPushButton *btnOk = ui->buttonBox->button(QDialogButtonBox::Ok);
    if (btnOk) {
        connect(btnOk, &QPushButton::clicked, this, &MonitorSettingsDialog::btn_accepted);
    }
}

MonitorSettingsDialog::~MonitorSettingsDialog() {
    delete ui;
}

void MonitorSettingsDialog::btn_addMath() {
    int row = ui->tableMathOps->rowCount();
    ui->tableMathOps->insertRow(row);

    auto *comboOp = new QComboBox();
    comboOp->addItems({"+", "-", "*", "/"});
    ui->tableMathOps->setCellWidget(row, 0, comboOp);

    auto *itemVal = new QTableWidgetItem("1.0");
    ui->tableMathOps->setItem(row, 1, itemVal);
}

void MonitorSettingsDialog::btn_delMath() {
    int row = ui->tableMathOps->currentRow();
    if (row >= 0) {
        ui->tableMathOps->removeRow(row);
    }
}

void MonitorSettingsDialog::btn_moveUpMath() {
    int row = ui->tableMathOps->currentRow();
    if (row > 0) {
        QString op1 = qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(row, 0))->currentText();
        QString val1 = ui->tableMathOps->item(row, 1)->text();

        QString op2 = qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(row-1, 0))->currentText();
        QString val2 = ui->tableMathOps->item(row-1, 1)->text();

        qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(row, 0))->setCurrentText(op2);
        ui->tableMathOps->item(row, 1)->setText(val2);

        qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(row-1, 0))->setCurrentText(op1);
        ui->tableMathOps->item(row-1, 1)->setText(val1);

        ui->tableMathOps->selectRow(row - 1);
    }
}

void MonitorSettingsDialog::btn_moveDownMath() {
    int row = ui->tableMathOps->currentRow();
    if (row >= 0 && row < ui->tableMathOps->rowCount() - 1) {
        QString op1 = qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(row, 0))->currentText();
        QString val1 = ui->tableMathOps->item(row, 1)->text();

        QString op2 = qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(row+1, 0))->currentText();
        QString val2 = ui->tableMathOps->item(row+1, 1)->text();

        qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(row, 0))->setCurrentText(op2);
        ui->tableMathOps->item(row, 1)->setText(val2);

        qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(row+1, 0))->setCurrentText(op1);
        ui->tableMathOps->item(row+1, 1)->setText(val1);

        ui->tableMathOps->selectRow(row + 1);
    }
}

MonitorRule MonitorSettingsDialog::collectRuleFromUI() const {
    MonitorRule rule;

    rule.name = ui->leParamName->text().trimmed();

    QString frameStr = ui->comboFrameId->currentText().trimmed();
    if (frameStr.startsWith("0x", Qt::CaseInsensitive)) {
        frameStr = frameStr.mid(2);
    }
    rule.frameId = frameStr.toInt(nullptr, 16);

    rule.byteOffset = ui->spinByteStart->value();
    rule.bitOffset = ui->spinBitOffset->value();
    rule.bitLength = ui->spinBitLength->value();

    rule.inputType = MonitorRule::stringToDataType(ui->comboDataType->currentText());
    rule.outputType = MonitorRule::stringToDataType(ui->comboOutType->currentText());

    for (int i = 0; i < ui->tableMathOps->rowCount(); ++i) {
        MathOperation mathOp{};

        auto *combo = qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(i, 0));
        if (combo) {
            mathOp.op = MonitorRule::stringToMathOp(combo->currentText());
        }

        QTableWidgetItem *valItem = ui->tableMathOps->item(i, 1);
        if (valItem) {
            mathOp.value = valItem->text().toDouble();
        }

        rule.mathOps.append(mathOp);
    }

    return rule;
}

void MonitorSettingsDialog::btn_addParam() {
    if (ui->leParamName->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "提示", "参数名称不能为空！");
        return;
    }
    if (ui->comboFrameId->currentText().trimmed().isEmpty()) {
        QMessageBox::warning(this, "提示", "参数所在帧 ID 不能为空！");
        return;
    }

    MonitorRule newRule = collectRuleFromUI();

    addRuleToTable(newRule, -1);
}

void MonitorSettingsDialog::addRuleToTable(const MonitorRule &rule, int row) {
    // 如果 row 为 -1，说明是在末尾追加；如果是具体数字，说明是在修改现有的行
    if (row == -1) {
        row = ui->tableParams->rowCount();
        ui->tableParams->insertRow(row);
    }

    ui->tableParams->setItem(row, 0, new QTableWidgetItem(rule.name));

    QString frameHex = QString("0x%1").arg(rule.frameId, 2, 16, QChar('0')).toUpper();
    ui->tableParams->setItem(row, 1, new QTableWidgetItem(frameHex));

    ui->tableParams->setItem(row, 2, new QTableWidgetItem(QString::number(rule.byteOffset)));
    ui->tableParams->setItem(row, 3, new QTableWidgetItem(MonitorRule::dataTypeToString(rule.inputType)));
    ui->tableParams->setItem(row, 4, new QTableWidgetItem(QString::number(rule.bitOffset)));
    ui->tableParams->setItem(row, 5, new QTableWidgetItem(QString::number(rule.bitLength)));

    QVariant var;
    var.setValue(rule);
    ui->tableParams->item(row, 0)->setData(Qt::UserRole, var);
}

void MonitorSettingsDialog::btn_updateParam() {
    int row = ui->tableParams->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "提示", "请先在下方表格选中要修改的参数！");
        return;
    }

    MonitorRule updatedRule = collectRuleFromUI();
    addRuleToTable(updatedRule, row);
}

void MonitorSettingsDialog::btn_delParam() {
    int row = ui->tableParams->currentRow();
    if (row >= 0) {
        ui->tableParams->removeRow(row);
    }
}

void MonitorSettingsDialog::btn_clearForm() {
    ui->leParamName->clear();
    ui->comboFrameId->setCurrentText("");
    ui->comboDataType->setCurrentIndex(0); // 默认选第一项
    ui->spinByteStart->setValue(0);
    ui->spinBitOffset->setValue(0);
    ui->spinBitLength->setValue(8);
    ui->comboOutType->setCurrentIndex(0);

    ui->tableMathOps->setRowCount(0); // 清空数学运算表
}

void MonitorSettingsDialog::onParamTableItemClicked() {
    int row = ui->tableParams->currentRow();
    if (row < 0) return;

    QVariant var = ui->tableParams->item(row, 0)->data(Qt::UserRole);
    auto rule = var.value<MonitorRule>();

    ui->leParamName->setText(rule.name);
    ui->comboFrameId->setCurrentText(QString("0x%1").arg(rule.frameId, 2, 16, QChar('0')).toUpper());
    ui->spinByteStart->setValue(rule.byteOffset);
    ui->spinBitOffset->setValue(rule.bitOffset);
    ui->spinBitLength->setValue(rule.bitLength);
    ui->comboDataType->setCurrentText(MonitorRule::dataTypeToString(rule.inputType));
    ui->comboOutType->setCurrentText(MonitorRule::dataTypeToString(rule.outputType));

    ui->tableMathOps->setRowCount(0);
    for (const MathOperation &op : rule.mathOps) {
        btn_addMath();
        int lastRow = ui->tableMathOps->rowCount() - 1;

        auto *combo = qobject_cast<QComboBox*>(ui->tableMathOps->cellWidget(lastRow, 0));
        if (combo) combo->setCurrentText(MonitorRule::mathOpToString(op.op));

        ui->tableMathOps->item(lastRow, 1)->setText(QString::number(op.value));
    }
}

void MonitorSettingsDialog::btn_accepted() {
    if (ui->tableParams->rowCount() == 0) {
        QMessageBox::StandardButton reply = QMessageBox::question(this, "确认",
                                                                  "您没有添加任何监控参数，确定要关闭吗？", QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No) return;
    }

    this->accept();
}

QList<MonitorRule> MonitorSettingsDialog::getRules() const {
    QList<MonitorRule> rules;
    for (int i = 0; i < ui->tableParams->rowCount(); ++i) {
        QVariant var = ui->tableParams->item(i, 0)->data(Qt::UserRole);
        rules.append(var.value<MonitorRule>());
    }
    return rules;
}

void MonitorSettingsDialog::setRules(const QList<MonitorRule> &rules) {
    ui->tableParams->setRowCount(0);
    for (const auto &rule : rules) {
        addRuleToTable(rule, -1);
    }
}