/**************************************************************************
// File Name    : mainwindow.cpp
// Author       : Saravanan
// Created Date : 03-12-2026
// Revision Date: 03-12-2026
// Description  : Implementation of Employee Portal Login MainWindow.
//                Connects to SQLite (employee.db), creates required
//                tables, seeds default accounts/employees if empty, and
//                authenticates users via Q_buttonBox.
**************************************************************************/
/**************************************************************************
// Company Name : Data Patterns (India) Limited
// Address      : SIPCOT IT Park, Siruseri, Chennai
// Email        : support@datapatterns.co.in
// Phone        : +91-44-47414000
// FAX          : +91-44-47414444
**************************************************************************/

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "dp_actionlogger.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QCoreApplication>
#include <QPushButton>

/**************************************************************************
// Name                      : MainWindow
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Added high-contrast light stylesheet,
//                             Q_buttonBox wiring, and SQLite setup
// Description               : Initializes login UI, forces dark text on
//                             white background, configures Q_buttonBox,
//                             and opens SQLite database connection.
**************************************************************************/
MainWindow::MainWindow(QWidget *pParent)
    : QMainWindow(pParent)
    , ui(new Ui::MainWindow)
    , m_pWorkAreaWidget(nullptr)
{
    QPushButton *pOkButton = nullptr;

    ui->setupUi(this);
    this->setWindowTitle("Employee Portal - Login");

    this->setStyleSheet(
        "QMainWindow, QWidget {"
        "  background-color: #FFFFFF;"
        "  color: #1E1E1E;"
        "}"
        "QLineEdit {"
        "  background-color: #FFFFFF;"
        "  color: #1E1E1E;"
        "  border: 1px solid #B0B0B0;"
        "  border-radius: 3px;"
        "  padding: 2px 6px;"
        "}"
        "QPushButton {"
        "  background-color: #F0F0F0;"
        "  color: #1E1E1E;"
        "  border: 1px solid #A0A0A0;"
        "  border-radius: 4px;"
        "  padding: 4px 12px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #E0E0E0;"
        "}"
        );

    ui->q_lineedit_password->setEchoMode(QLineEdit::Password);
    ui->q_lineedit_username->setPlaceholderText("Enter Username");
    ui->q_lineedit_password->setPlaceholderText("Enter Password");

    pOkButton = ui->Q_buttonBox->button(QDialogButtonBox::Ok);
    if(pOkButton != nullptr)
    {
        pOkButton->setText("Login");
        pOkButton->setDefault(true);
    }

    connect(ui->q_lineedit_username, &QLineEdit::returnPressed,
            ui->q_lineedit_password, QOverload<>::of(&QWidget::setFocus));
    connect(ui->q_lineedit_password, &QLineEdit::returnPressed,
            this, &MainWindow::on_Q_buttonBox_accepted);

    if(InitializeDatabase() == true)
    {
        (void)EnsureDatabaseTables();
    }
    else
    {
        QMessageBox::critical(this,
                              "Database Connection Error",
                              "Unable to connect to employee.db. Please verify database permissions.");
    }
}

/**************************************************************************
// Name                      : ~MainWindow
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Cleanly release work_area and DB resources
// Description               : Frees allocated work_area widget, closes
//                             SQLite connection, and deletes UI pointer.
**************************************************************************/
MainWindow::~MainWindow()
{
    if(m_pWorkAreaWidget != nullptr)
    {
        delete m_pWorkAreaWidget;
        m_pWorkAreaWidget = nullptr;
    }

    if(m_dbConnection.isOpen() == true)
    {
        m_dbConnection.close();
    }

    delete ui;
    ui = nullptr;
}

/**************************************************************************
// Name                      : InitializeDatabase
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Establish default QSQLITE connection
// Description               : Opens employee.db in the application folder.
//                             Returns true on success, false on failure.
**************************************************************************/
bool MainWindow::InitializeDatabase(void)
{
    bool bDbOpened = false;
    QString strDbPath = QCoreApplication::applicationDirPath() + "/employee.db";

    if(QSqlDatabase::contains(QSqlDatabase::defaultConnection) == true)
    {
        m_dbConnection = QSqlDatabase::database(QSqlDatabase::defaultConnection);
    }
    else
    {
        m_dbConnection = QSqlDatabase::addDatabase("QSQLITE");
        m_dbConnection.setDatabaseName(strDbPath);
    }

    if(m_dbConnection.open() == true)
    {
        bDbOpened = true;
    }
    else
    {
        ActionLogger::instance().logError("SQLite open failed: " + m_dbConnection.lastError().text());
        bDbOpened = false;
    }

    return bDbOpened;
}

/**************************************************************************
// Name                      : EnsureDatabaseTables
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Create employee_users, emp_credentials,
//                             and employee_history tables if missing
// Description               : Executes CREATE TABLE IF NOT EXISTS queries
//                             and seeds default login accounts if empty.
**************************************************************************/
bool MainWindow::EnsureDatabaseTables(void)
{
    bool bAllTablesReady = true;
    QSqlQuery sqlQuery;

    if(sqlQuery.exec(
            "CREATE TABLE IF NOT EXISTS employee_users ("
            "  sl_no      INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  emp_id     INTEGER NOT NULL UNIQUE,"
            "  emp_name   TEXT NOT NULL,"
            "  department TEXT NOT NULL,"
            "  dob        TEXT NOT NULL,"
            "  doj        TEXT NOT NULL"
            ")") == false)
    {
        ActionLogger::instance().logError("Failed to create employee_users: " + sqlQuery.lastError().text());
        bAllTablesReady = false;
    }

    if(sqlQuery.exec(
            "CREATE TABLE IF NOT EXISTS emp_credentials ("
            "  cred_id  INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  username TEXT NOT NULL UNIQUE,"
            "  password TEXT NOT NULL,"
            "  role     TEXT NOT NULL DEFAULT 'employee'"
            ")") == false)
    {
        ActionLogger::instance().logError("Failed to create emp_credentials: " + sqlQuery.lastError().text());
        bAllTablesReady = false;
    }

    if(sqlQuery.exec(
            "CREATE TABLE IF NOT EXISTS employee_history ("
            "  history_id     INTEGER PRIMARY KEY AUTOINCREMENT,"
            "  emp_id         INTEGER NOT NULL,"
            "  action_type    TEXT NOT NULL,"
            "  change_details TEXT,"
            "  changed_by     TEXT,"
            "  timestamp      TEXT DEFAULT (datetime('now', 'localtime'))"
            ")") == false)
    {
        ActionLogger::instance().logError("Failed to create employee_history: " + sqlQuery.lastError().text());
        bAllTablesReady = false;
    }

    if((sqlQuery.exec("SELECT COUNT(*) FROM emp_credentials") == true) && (sqlQuery.next() == true))
    {
        if(sqlQuery.value(0).toInt() == 0)
        {
            (void)sqlQuery.exec(
                "INSERT INTO emp_credentials (username, password, role) VALUES "
                "('admin', 'admin123', 'admin'), "
                "('saravanan', 'emp123', 'employee')"
                );
        }
    }

    sqlQuery.finish();
    return bAllTablesReady;
}

/**************************************************************************
// Name                      : on_Q_buttonBox_accepted
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Auto-connected Go-To-Slot for Q_buttonBox OK
// Description               : Validates credentials against emp_credentials
//                             and opens work_area on successful login.
**************************************************************************/
void MainWindow::on_Q_buttonBox_accepted()
{
    QString strUserName = ui->q_lineedit_username->text().trimmed();
    QString strPassword = ui->q_lineedit_password->text();
    QString strRole = "";
    QSqlQuery sqlAuth;

    if((strUserName.isEmpty() == true) || (strPassword.isEmpty() == true))
    {
        QMessageBox::warning(this, "Login Error", "Please enter both UserName and Password.");
        return;
    }

    sqlAuth.prepare("SELECT role FROM emp_credentials "
                    "WHERE username = :username AND password = :password");
    sqlAuth.bindValue(":username", strUserName);
    sqlAuth.bindValue(":password", strPassword);

    if((sqlAuth.exec() == true) && (sqlAuth.next() == true))
    {
        strRole = sqlAuth.value("role").toString();
        sqlAuth.finish();

        if(m_pWorkAreaWidget == nullptr)
        {
            m_pWorkAreaWidget = new work_area();
        }

        m_pWorkAreaWidget->SetLoggedInUser(strUserName, strRole);
        this->hide();
        m_pWorkAreaWidget->show();
    }
    else
    {
        sqlAuth.finish();
        ActionLogger::instance().logWarning("Invalid login attempt for username: " + strUserName);
        QMessageBox::critical(this, "Authentication Failed", "Invalid UserName or Password.");
    }
}

/**************************************************************************
// Name                      : on_Q_buttonBox_rejected
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Auto-connected Go-To-Slot for Q_buttonBox Cancel
// Description               : Clears username and password input fields
//                             and resets keyboard focus to username.
**************************************************************************/
void MainWindow::on_Q_buttonBox_rejected()
{
    ui->q_lineedit_username->clear();
    ui->q_lineedit_password->clear();
    ui->q_lineedit_username->setFocus();
}