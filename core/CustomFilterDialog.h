//
// Created by WIND on 2026/4/20.
//

#ifndef NETTOOL_CUSTOMFILTERDIALOG_H
#define NETTOOL_CUSTOMFILTERDIALOG_H

#include <QDialog>
#include <QString>
#include <QList>
#include <QMap>

// 单条特征过滤规则
struct FilterRule {
    bool enabled;      // 是否启用该规则
    QString name;      // 规则名称/说明 (如 "Modbus 头部")
    int offset;        // 字节偏移量
    QString hexCode;   // 特征码 (Hex 字符串，如 "55 AA 01")
};

using TemplateMap = QMap<QString, QList<FilterRule>>;

namespace Ui {class CustomFilterDialog;}

class CustomFilterDialog : public QDialog
{
Q_OBJECT

public:
    explicit CustomFilterDialog(QWidget *parent = nullptr);
    ~CustomFilterDialog();

    QList<FilterRule> getActiveRules() const;

private slots:
    void btn_addRule();            // 点击 "+ 添加过滤条件"
    void btn_saveTemplate();       // 点击 "保存模板"
    void btn_deleteTemplate();     // 点击 "删除模板"

    // 下拉框切换模板
    void on_comboTemplates_currentTextChanged(const QString &text);
    void accept() override;
    void onDeleteRuleRowClicked();

private:
    Ui::CustomFilterDialog *ui;

    TemplateMap templateData;

    void loadTemplatesFromSettings();        // 从 QSettings (JSON) 读取所有模板
    void saveTemplatesToSettings();          // 将所有模板存入 QSettings (JSON)

    void refreshTableFromCurrentTemplate();  // 根据当前下拉框选中的模板，刷新表格UI
    void saveTableToCurrentTemplate();       // 将当前表格中用户修改的内容，同步到 templateData 内存中

    void addRuleToTable(const FilterRule &rule); // 在表格末尾插入一行 UI
};

#endif //NETTOOL_CUSTOMFILTERDIALOG_H
