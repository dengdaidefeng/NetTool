//
// Created by WIND on 2026/3/19.
//

#ifndef NETTOOL_MONITORSETTINGSDIALOG_H
#define NETTOOL_MONITORSETTINGSDIALOG_H

#include <QDialog>
#include <QList>
#include "../core/MonitorRule.h"

namespace Ui { class MonitorSettingsDialog; }

class MonitorSettingsDialog : public QDialog
{
Q_OBJECT

public:
    explicit MonitorSettingsDialog(QWidget *parent = nullptr);
    ~MonitorSettingsDialog();

    QList<MonitorRule> getRules() const;

    void setRules(const QList<MonitorRule> &rules);

private slots:
    void btn_addMath();
    void btn_delMath();
    void btn_moveUpMath();
    void btn_moveDownMath();

    void btn_addParam();
    void btn_updateParam();
    void btn_delParam();
    void btn_clearForm();

    void onParamTableItemClicked();

    void btn_accepted();

private:
    Ui::MonitorSettingsDialog *ui;

    void addRuleToTable(const MonitorRule &rule, int row = -1);

    MonitorRule collectRuleFromUI() const;
};

#endif //NETTOOL_MONITORSETTINGSDIALOG_H
