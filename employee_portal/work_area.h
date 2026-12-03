/**************************************************************************
// File Name    : work_area.h
// Author       : Saravanan
// Created Date : 03-12-2026
// Revision Date: 03-12-2026
// Description  : Header file for the Employee Portal work_area widget.
//                Matches work_area.ui (Ui::work_area, QWidget base,
//                q_textedit_actionlogger) using Hungarian notation and
//                Qt Designer Go-To-Slot auto-connections.
**************************************************************************/
/**************************************************************************
// Company Name : Data Patterns (India) Limited
// Address      : SIPCOT IT Park, Siruseri, Chennai
// Email        : support@datapatterns.co.in
// Phone        : +91-44-47414000
// FAX          : +91-44-47414444
**************************************************************************/

#ifndef WORK_AREA_H
#define WORK_AREA_H

#include <QWidget>
#include <QSqlQueryModel>
#include <QModelIndex>
#include <QStatusBar>
#include <QLabel>
#include <QMenuBar>
#include <QAction>
#include "ui_work_area.h"

#define APP_VERSION "Version: 1.0.0"

class work_area : public QWidget
{
    Q_OBJECT

public:
    explicit work_area(QWidget *pParent = nullptr);
    ~work_area();
    void SetLoggedInUser(const QString &rkstrUserName, const QString &rkstrRole);

private slots:
    void on_pb_add_user_clicked();
    void on_pb_update_user_clicked();
    void on_pb_delete_user_clicked();
    void on_pb_changes_ViewHistory_clicked();
    void on_pb_exportToExcel_clicked();
    void on_q_emplistTable_clicked(const QModelIndex &rkIndex);
    void OnMenuAddUserTriggered(void);

private:
    Ui::work_area *ui;
    QSqlQueryModel *m_pEmployeeModel;
    QStatusBar *m_pStatusBar;
    QLabel *m_pVersionLabel;
    QMenuBar *m_pMenuBar;
    QAction *m_pAddUserAction;
    QString m_strLoggedInRole;
    QString m_strLoggedInName;

    void SetupActionLoggerDisplay(void);
    void ConfigureInputControls(void);
    void SetupMenuBar(void);
    void SetupStatusBar(void);
    void LoadEmployeeTable(void);
    void ApplyRolePermissions(void);
    void ClearInputFields(void);
    bool VerifyAdminCredentialsPopup(QString &rstrVerifiedAdminUser);
    void RecordHistoryLog(const int kiTargetEmpId,
                          const QString &rkstrAction,
                          const QString &rkstrDetails);
};

#endif // WORK_AREA_H