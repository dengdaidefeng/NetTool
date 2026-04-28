//
// Created by WIND on 2026/4/20.
//

#include "CustomFilterDialog.h"
#include "../ui/ui_CustomFilterDialog.h"
#include <QSettings>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QCheckBox>
#include <QPushButton>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QDebug>
#include <QDir>

CustomFilterDialog::CustomFilterDialog(QWidget *parent):
    ui(new Ui::CustomFilterDialog)
{
    ui->setupUi(this);

    ui->tableRules->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    ui->tableRules->verticalHeader()->setVisible(false);

    loadTemplatesFromSettings();

    connect(ui->btnAddRule, &QPushButton::clicked,
            this, &CustomFilterDialog::btn_addRule);
    connect(ui->btnSaveTemplate, &QPushButton::clicked,
            this, &CustomFilterDialog::btn_saveTemplate);
    connect(ui->btnDeleteTemplate, &QPushButton::clicked,
            this, &CustomFilterDialog::btn_deleteTemplate);
}

CustomFilterDialog::~CustomFilterDialog(){
    delete ui;
}

QList<FilterRule> CustomFilterDialog::getActiveRules() const {
    QList<FilterRule> activeRules;
    for (int i = 0; i < ui->tableRules->rowCount(); ++i) {
        QWidget* widget = ui->tableRules->cellWidget(i, 0);
        QCheckBox* chk = widget ? widget->findChild<QCheckBox*>() : nullptr;

        if (chk && chk->isChecked()) {
            FilterRule rule;
            rule.enabled = true;
            rule.name = ui->tableRules->item(i, 1)->text();
            rule.offset = ui->tableRules->item(i, 2)->text().toInt();
            rule.hexCode = ui->tableRules->item(i, 3)->text();

            if (!rule.hexCode.trimmed().isEmpty()) {
                activeRules.append(rule);
            }
        }
    }
    return activeRules;
}

void CustomFilterDialog::btn_addRule() {
    FilterRule newRule = {true, "新规则", 0, ""};
    addRuleToTable(newRule);
}

void CustomFilterDialog::btn_saveTemplate() {
    QString currentName = ui->comboTemplates->currentText().trimmed();
    if (currentName.isEmpty()) {
        QMessageBox::warning(this, "提示", "模板名称不能为空！");
        return;
    }

    saveTableToCurrentTemplate();

    saveTemplatesToSettings();

    if (ui->comboTemplates->findText(currentName) == -1) {
        ui->comboTemplates->blockSignals(true);
        ui->comboTemplates->addItem(currentName);
        ui->comboTemplates->blockSignals(false);
    }

    QMessageBox::information(this, "成功", QString("模板 '%1' 已保存！").arg(currentName));
}

void CustomFilterDialog::btn_deleteTemplate() {
    QString currentName = ui->comboTemplates->currentText().trimmed();
    if (currentName.isEmpty() || !templateData.contains(currentName)) {
        return;
    }

    int ret = QMessageBox::question(this, "确认删除", QString("确定要删除模板 '%1' 吗？").arg(currentName));
    if (ret == QMessageBox::Yes) {
        templateData.remove(currentName);
        saveTemplatesToSettings();
        int index = ui->comboTemplates->findText(currentName);
        if (index != -1) {
            ui->comboTemplates->removeItem(index);
        }

        ui->tableRules->setRowCount(0);
    }
}

void CustomFilterDialog::on_comboTemplates_currentTextChanged(const QString &text) {
    if (!templateData.contains(text)) {
        return;
    }
    refreshTableFromCurrentTemplate();
}

void CustomFilterDialog::accept() {
    saveTableToCurrentTemplate();
    saveTemplatesToSettings();
    QDialog::accept();
}

void CustomFilterDialog::onDeleteRuleRowClicked() {
    auto *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    for (int i = 0; i < ui->tableRules->rowCount(); ++i) {
        if (ui->tableRules->cellWidget(i, 4) == btn) {
            ui->tableRules->removeRow(i);
            break;
        }
    }
}

void CustomFilterDialog::loadTemplatesFromSettings() {
    QSettings settings(QDir::currentPath() + "/config.ini", QSettings::IniFormat);
    QString jsonStr = settings.value("CustomFilters/TemplatesData").toString();

    if (jsonStr.isEmpty()) return;

    QJsonDocument doc = QJsonDocument::fromJson(jsonStr.toUtf8());
    QJsonObject rootObj = doc.object();
    QJsonObject templatesObj = rootObj["Templates"].toObject();

    templateData.clear();

    ui->comboTemplates->blockSignals(true);
    ui->comboTemplates->clear();

    for (const QString& tempName : templatesObj.keys()) {
        QJsonArray rulesArray = templatesObj[tempName].toArray();
        QList<FilterRule> rulesList;
        for (int i = 0; i < rulesArray.size(); ++i) {
            QJsonObject ruleObj = rulesArray[i].toObject();
            FilterRule rule;
            rule.enabled = ruleObj["enabled"].toBool();
            rule.name = ruleObj["name"].toString();
            rule.offset = ruleObj["offset"].toInt();
            rule.hexCode = ruleObj["hexCode"].toString();
            rulesList.append(rule);
        }
        templateData[tempName] = rulesList;
        ui->comboTemplates->addItem(tempName);
    }

    QString lastUsed = rootObj["LastUsedTemplate"].toString();
    if (templateData.contains(lastUsed)) {
        ui->comboTemplates->setCurrentText(lastUsed);
    }
    ui->comboTemplates->blockSignals(false);

    refreshTableFromCurrentTemplate();
}

void CustomFilterDialog::saveTemplatesToSettings() {
    QJsonObject rootObj;
    QJsonObject templatesObj;

    // 1. 将数据转成 JSON 对象
    for (auto it = templateData.begin(); it != templateData.end(); ++it) {
        QJsonArray rulesArray;
        for (const FilterRule& rule : it.value()) {
            QJsonObject ruleObj;
            ruleObj["enabled"] = rule.enabled;
            ruleObj["name"] = rule.name;
            ruleObj["offset"] = rule.offset;
            ruleObj["hexCode"] = rule.hexCode;
            rulesArray.append(ruleObj);
        }
        templatesObj[it.key()] = rulesArray;
    }

    rootObj["Templates"] = templatesObj;
    rootObj["LastUsedTemplate"] = ui->comboTemplates->currentText();

    // 2. 写入 config.ini 文件
    QSettings settings(QDir::currentPath() + "/config.ini", QSettings::IniFormat);
    // 生成紧凑的 JSON 字符串存放到 CustomFilters 分组下
    settings.setValue("CustomFilters/TemplatesData", QJsonDocument(rootObj).toJson(QJsonDocument::Compact));
}

void CustomFilterDialog::refreshTableFromCurrentTemplate() {
    QString currentName = ui->comboTemplates->currentText();
    ui->tableRules->setRowCount(0); // 清空表格

    if (templateData.contains(currentName)) {
        QList<FilterRule> rules = templateData.value(currentName);
        for (const FilterRule &rule : rules) {
            addRuleToTable(rule);
        }
    }
}

void CustomFilterDialog::saveTableToCurrentTemplate() {
    QString currentName = ui->comboTemplates->currentText().trimmed();
    if (currentName.isEmpty()) return;

    QList<FilterRule> rules;
    for (int i = 0; i < ui->tableRules->rowCount(); ++i) {
        FilterRule rule;

        QWidget* widget = ui->tableRules->cellWidget(i, 0);
        QCheckBox* chk = widget ? widget->findChild<QCheckBox*>() : nullptr;
        rule.enabled = chk ? chk->isChecked() : false;

        rule.name = ui->tableRules->item(i, 1)->text();
        rule.offset = ui->tableRules->item(i, 2)->text().toInt();
        rule.hexCode = ui->tableRules->item(i, 3)->text();

        rules.append(rule);
    }

    templateData[currentName] = rules;
}

void CustomFilterDialog::addRuleToTable(const FilterRule &rule) {
    int row = ui->tableRules->rowCount();
    ui->tableRules->insertRow(row);

    auto *cbWidget = new QWidget();
    auto *cbLayout = new QHBoxLayout(cbWidget);
    auto *cb = new QCheckBox();
    cb->setChecked(rule.enabled);
    cbLayout->addWidget(cb);
    cbLayout->setAlignment(Qt::AlignCenter);
    cbLayout->setContentsMargins(0, 0, 0, 0);
    ui->tableRules->setCellWidget(row, 0, cbWidget);

    ui->tableRules->setItem(row, 1, new QTableWidgetItem(rule.name));
    ui->tableRules->setItem(row, 2, new QTableWidgetItem(QString::number(rule.offset)));
    ui->tableRules->setItem(row, 3, new QTableWidgetItem(rule.hexCode));

    auto *btnDelete = new QPushButton("删除");
    btnDelete->setStyleSheet("color: red;");
    connect(btnDelete, &QPushButton::clicked, this, &CustomFilterDialog::onDeleteRuleRowClicked);
    ui->tableRules->setCellWidget(row, 4, btnDelete);
}
