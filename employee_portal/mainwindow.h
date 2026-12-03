/**************************************************************************
// File Name    : mainwindow.h
// Author       : Saravanan
// Created Date : 03-12-2026
// Revision Date: 03-12-2026
// Description  : Header file for the Employee Portal Login MainWindow.
//                Manages SQLite connection, schema creation, and login
//                authentication via Q_buttonBox.
**************************************************************************/
/**************************************************************************
// Company Name : Data Patterns (India) Limited
// Address      : SIPCOT IT Park, Siruseri, Chennai
// Email        : support@datapatterns.co.in
// Phone        : +91-44-47414000
// FAX          : +91-44-47414444
**************************************************************************/

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include "work_area.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *pParent = nullptr);
    ~MainWindow();

private slots:
    void on_Q_buttonBox_accepted();
    void on_Q_buttonBox_rejected();

private:
    Ui::MainWindow *ui;
    QSqlDatabase m_dbConnection;
    work_area *m_pWorkAreaWidget;

    bool InitializeDatabase(void);
    bool EnsureDatabaseTables(void);
};

#endif // MAINWINDOW_H