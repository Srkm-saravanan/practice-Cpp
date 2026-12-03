/**************************************************************************
// File Name    : work_area.cpp
// Author       : Saravanan
// Created Date : 03-12-2026
// Revision Date: 03-12-2026
// Description  : Implementation of Employee Work Area CRUD operations,
//                admin credential creation & verification, audit history,
//                CSV export, and ActionLogger display using Hungarian
//                notation and non-Yoda conditional checks.
**************************************************************************/
/**************************************************************************
// Company Name : Data Patterns (India) Limited
// Address      : SIPCOT IT Park, Siruseri, Chennai
// Email        : support@datapatterns.co.in
// Phone        : +91-44-47414000
// FAX          : +91-44-47414444
**************************************************************************/

#include "work_area.h"
#include "dp_actionlogger.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QFont>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDate>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QMenu>

/**************************************************************************
// Name                      : work_area
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Matched home practice UI (QWidget base and
//                             q_textedit_actionlogger)
// Description               : Initializes work_area UI, menu bar, status
//                             bar, ActionLogger QTextEdit display, input
//                             controls, and table view.
**************************************************************************/
work_area::work_area(QWidget *pParent)
    : QWidget(pParent)
    , ui(new Ui::work_area)
    , m_pEmployeeModel(nullptr)
    , m_pStatusBar(nullptr)
    , m_pVersionLabel(nullptr)
    , m_pMenuBar(nullptr)
    , m_pAddUserAction(nullptr)
    , m_strLoggedInRole("")
    , m_strLoggedInName("")
{
    ui->setupUi(this);
    this->setStyleSheet(
        "QWidget { background-color: #FFFFFF; color: #1E1E1E; }"
        "QLineEdit, QSpinBox, QComboBox, QDateEdit {"
        "  background-color: #FFFFFF;"
        "  color: #1E1E1E;"
        "  border: 1px solid #B0B0B0;"
        "  border-radius: 3px;"
        "  padding: 2px 4px;"
        "}"
        "QPushButton {"
        "  background-color: #F0F0F0;"
        "  color: #1E1E1E;"
        "  border: 1px solid #A0A0A0;"
        "  border-radius: 4px;"
        "}"
        "QPushButton:hover { background-color: #E0E0E0; }"
        "QPushButton:disabled { background-color: #F7F7F7; color: #9E9E9E; }"
        "QHeaderView::section {"
        "  background-color: #E8E8E8;"
        "  color: #1E1E1E;"
        "  border: 1px solid #C8C8C8;"
        "  padding: 4px;"
        "}"
        "QMenuBar, QMenu, QStatusBar {"
        "  background-color: #F5F5F5;"
        "  color: #1E1E1E;"
        "}"
        );
    this->setWindowTitle("Employee Work Area");
    this->setMinimumSize(670, 510);

    ui->pb_exportToExcel->setText("Export");
    ui->pb_update_user->setText("Update");

    SetupMenuBar();
    SetupStatusBar();
    SetupActionLoggerDisplay();
    ConfigureInputControls();

    m_pEmployeeModel = new QSqlQueryModel(this);

    ui->q_emplistTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->q_emplistTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->q_emplistTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    LoadEmployeeTable();
}

/**************************************************************************
// Name                      : ~work_area
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Clean model and UI pointer release
// Description               : Frees allocated QSqlQueryModel and UI memory.
**************************************************************************/
work_area::~work_area()
{
    if(m_pEmployeeModel != nullptr)
    {
        delete m_pEmployeeModel;
        m_pEmployeeModel = nullptr;
    }

    delete ui;
    ui = nullptr;
}

/**************************************************************************
// Name                      : SetupActionLoggerDisplay
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Style q_textedit_actionlogger for dark log output
// Description               : Applies dark console styling to
//                             q_textedit_actionlogger and registers it
//                             with ActionLogger::instance().
**************************************************************************/
void work_area::SetupActionLoggerDisplay(void)
{
    QFont logFont("Consolas", 9);

    ui->q_textedit_actionlogger->setStyleSheet(
        "QTextEdit {"
        "  background-color: #1E1E1E;"
        "  color: #FFFFFF;"
        "  border: 1px solid #3C3C3C;"
        "  border-radius: 4px;"
        "  padding: 4px;"
        "}"
        );

    ActionLogger::instance().initialize(ui->q_textedit_actionlogger, logFont);
    ActionLogger::instance().logInfo("Work Area initialized.");
}

/**************************************************************************
// Name                      : ConfigureInputControls
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Configure SpinBox, ComboBox, and QDateEdit
// Description               : Sets valid ranges for Employee ID, populates
//                             departments, and enables calendar popups.
**************************************************************************/
void work_area::ConfigureInputControls(void)
{
    ui->q_spinBox_empid->setRange(1, 999999);
    ui->q_spinBox_empid->setEnabled(true);

    ui->q_comboBox_dept->clear();
    ui->q_comboBox_dept->addItems({"Software", "Hardware", "RF & Microwave", "ATE", "Quality", "HR"});

    ui->q_dateEdit_dob->setDisplayFormat("yyyy-MM-dd");
    ui->q_dateEdit_dob->setCalendarPopup(true);
    ui->q_dateEdit_dob->setMaximumDate(QDate::currentDate().addYears(-18));
    ui->q_dateEdit_dob->setDate(QDate(2000, 1, 1));

    ui->q_dateEdit_doj->setDisplayFormat("yyyy-MM-dd");
    ui->q_dateEdit_doj->setCalendarPopup(true);
    ui->q_dateEdit_doj->setMaximumDate(QDate::currentDate());
    ui->q_dateEdit_doj->setDate(QDate::currentDate());
}

/**************************************************************************
// Name                      : SetupMenuBar
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Add User Management menu bar
// Description               : Creates top menu bar with Add User action.
**************************************************************************/
void work_area::SetupMenuBar(void)
{
    QMenu *pUserMenu = nullptr;

    m_pMenuBar = new QMenuBar(this);
    m_pMenuBar->setGeometry(0, 0, this->width(), 24);
    pUserMenu = m_pMenuBar->addMenu("User Management");

    m_pAddUserAction = new QAction("Add User", this);
    m_pAddUserAction->setObjectName("add_user");
    pUserMenu->addAction(m_pAddUserAction);

    connect(m_pAddUserAction, &QAction::triggered,
            this, &work_area::OnMenuAddUserTriggered);
}

/**************************************************************************
// Name                      : SetupStatusBar
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Add bottom status bar with version label
// Description               : Creates status bar at the bottom of the
//                             widget showing status and APP_VERSION.
**************************************************************************/
void work_area::SetupStatusBar(void)
{
    m_pStatusBar = new QStatusBar(this);
    m_pStatusBar->setGeometry(0, this->height() - 24, this->width(), 24);

    m_pVersionLabel = new QLabel(APP_VERSION, this);
    m_pVersionLabel->setStyleSheet("font-weight: bold; padding-right: 8px;");
    m_pStatusBar->setSizeGripEnabled(false);
    m_pStatusBar->addPermanentWidget(m_pVersionLabel);
    m_pStatusBar->showMessage("Ready");
}

/**************************************************************************
// Name                      : SetLoggedInUser
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Set active username and role on login
// Description               : Updates greeting banner, applies role-based
//                             permissions, and refreshes the table.
**************************************************************************/
void work_area::SetLoggedInUser(const QString &rkstrUserName, const QString &rkstrRole)
{
    QString strDisplayRole = (rkstrRole == "admin") ? "Admin" : "Employee";

    m_strLoggedInName = rkstrUserName;
    m_strLoggedInRole = rkstrRole;

    ui->q_lbl_header_name_title->setStyleSheet("font-weight: bold; font-size: 13px;");
    ui->q_lbl_header_name_title->setText("Hello " + m_strLoggedInName + "  |  Role: " + strDisplayRole);

    ActionLogger::instance().logInfo("Active session started: " + m_strLoggedInName + " [Role: " + strDisplayRole + "]");

    ApplyRolePermissions();
    LoadEmployeeTable();
}

/**************************************************************************
// Name                      : ApplyRolePermissions
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Restrict Delete button to Admin role
// Description               : Enables Delete button only if logged-in
//                             user has the 'admin' role.
**************************************************************************/
void work_area::ApplyRolePermissions(void)
{
    bool bIsAdmin = (m_strLoggedInRole == "admin");

    ui->pb_add_user->setEnabled(true);
    ui->pb_delete_user->setEnabled(bIsAdmin);
    ui->pb_update_user->setEnabled(true);
    ui->pb_changes_ViewHistory->setEnabled(true);
    ui->pb_exportToExcel->setEnabled(true);
}

/**************************************************************************
// Name                      : LoadEmployeeTable
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Query employee_users with auto sl_no and
//                             calculated Age & Experience
// Description               : Loads employee records into q_emplistTable
//                             with dynamically computed Age and Exp (Yrs).
**************************************************************************/
void work_area::LoadEmployeeTable(void)
{
    QFont headerFont;
    QHeaderView *pHorizHeader = nullptr;
    QString strQuery = "";

    if(m_pEmployeeModel != nullptr)
    {
        strQuery =
            "SELECT "
            "  sl_no AS \"Sl. No\", "
            "  emp_id AS \"Emp ID\", "
            "  emp_name AS \"Employee Name\", "
            "  department AS \"Department\", "
            "  dob AS \"DOB\", "
            "  ((strftime('%Y', 'now') - strftime('%Y', dob)) - (strftime('%m-%d', 'now') < strftime('%m-%d', dob))) AS \"Age\", "
            "  doj AS \"DOJ\", "
            "  ((strftime('%Y', 'now') - strftime('%Y', doj)) - (strftime('%m-%d', 'now') < strftime('%m-%d', doj))) AS \"Exp (Yrs)\" "
            "FROM employee_users "
            "ORDER BY sl_no ASC";

        m_pEmployeeModel->setQuery(strQuery);

        if(m_pEmployeeModel->lastError().isValid() == true)
        {
            ActionLogger::instance().logError("Failed to load employee table: " + m_pEmployeeModel->lastError().text());
            QMessageBox::critical(this, "Database Error", m_pEmployeeModel->lastError().text());
        }
        else
        {
            ui->q_emplistTable->setModel(m_pEmployeeModel);

            pHorizHeader = ui->q_emplistTable->horizontalHeader();
            if(pHorizHeader != nullptr)
            {
                headerFont = pHorizHeader->font();
                headerFont.setBold(true);
                pHorizHeader->setFont(headerFont);
                pHorizHeader->setSectionResizeMode(QHeaderView::ResizeToContents);
                pHorizHeader->setStretchLastSection(true);
            }
        }
    }
}

/**************************************************************************
// Name                      : RecordHistoryLog
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Audit logging into employee_history
// Description               : Inserts an audit record for ADD, UPDATE,
//                             or DELETE operations.
**************************************************************************/
void work_area::RecordHistoryLog(const int kiTargetEmpId,
                                 const QString &rkstrAction,
                                 const QString &rkstrDetails)
{
    QSqlQuery sqlQuery;
    QString strActor = m_strLoggedInName + " (" + m_strLoggedInRole + ")";

    sqlQuery.prepare("INSERT INTO employee_history (emp_id, action_type, change_details, changed_by) "
                     "VALUES (:emp_id, :action_type, :change_details, :changed_by)");
    sqlQuery.bindValue(":emp_id", kiTargetEmpId);
    sqlQuery.bindValue(":action_type", rkstrAction);
    sqlQuery.bindValue(":change_details", rkstrDetails);
    sqlQuery.bindValue(":changed_by", strActor);

    (void)sqlQuery.exec();
    sqlQuery.finish();
}

/**************************************************************************
// Name                      : VerifyAdminCredentialsPopup
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Verify admin username & password popup
// Description               : Prompts for Admin credentials before running
//                             privileged actions. Returns true if valid.
**************************************************************************/
bool work_area::VerifyAdminCredentialsPopup(QString &rstrVerifiedAdminUser)
{
    bool bIsVerified = false;
    QDialog authDialog(this);
    QFormLayout formLayout(&authDialog);
    QLineEdit *pUserEdit = new QLineEdit(&authDialog);
    QLineEdit *pPassEdit = new QLineEdit(&authDialog);
    QDialogButtonBox *pButtonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                                                        Qt::Horizontal,
                                                        &authDialog);
    QString strAdminUser = "";
    QString strAdminPass = "";
    QSqlQuery sqlVerify;

    rstrVerifiedAdminUser = "";
    authDialog.setWindowTitle("Admin Authentication Required");
    authDialog.setMinimumWidth(320);

    pUserEdit->setPlaceholderText("Enter Admin Username");
    pPassEdit->setPlaceholderText("Enter Admin Password");
    pPassEdit->setEchoMode(QLineEdit::Password);

    formLayout.addRow("Admin Username:", pUserEdit);
    formLayout.addRow("Admin Password:", pPassEdit);
    formLayout.addRow(pButtonBox);

    connect(pButtonBox, &QDialogButtonBox::accepted, &authDialog, &QDialog::accept);
    connect(pButtonBox, &QDialogButtonBox::rejected, &authDialog, &QDialog::reject);

    if(authDialog.exec() == QDialog::Accepted)
    {
        strAdminUser = pUserEdit->text().trimmed();
        strAdminPass = pPassEdit->text();

        if((strAdminUser.isEmpty() == true) || (strAdminPass.isEmpty() == true))
        {
            ActionLogger::instance().logWarning("Admin verification aborted: empty credentials entered.");
            QMessageBox::warning(this, "Authentication Error", "Admin username and password are required.");
        }
        else
        {
            sqlVerify.prepare("SELECT username FROM emp_credentials "
                              "WHERE username = :username AND password = :password AND role = 'admin'");
            sqlVerify.bindValue(":username", strAdminUser);
            sqlVerify.bindValue(":password", strAdminPass);

            if((sqlVerify.exec() == true) && (sqlVerify.next() == true))
            {
                rstrVerifiedAdminUser = strAdminUser;
                bIsVerified = true;
            }
            else
            {
                ActionLogger::instance().logResultFailure("Verification blocked: incorrect admin credentials for '" + strAdminUser + "'.");
                QMessageBox::critical(this, "Incorrect Password", "Incorrect Admin username or password.");
            }

            sqlVerify.finish();
        }
    }
    else
    {
        ActionLogger::instance().logInfo("Admin authentication popup cancelled.");
    }

    return bIsVerified;
}

/**************************************************************************
// Name                      : OnMenuAddUserTriggered
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Create employee login credentials
// Description               : Prompts for new username/password, verifies
//                             Admin credentials, and inserts into
//                             emp_credentials.
**************************************************************************/
void work_area::OnMenuAddUserTriggered(void)
{
    QDialog createCredDialog(this);
    QFormLayout formLayout(&createCredDialog);
    QLineEdit *pUsernameEdit = new QLineEdit(&createCredDialog);
    QLineEdit *pPasswordEdit = new QLineEdit(&createCredDialog);
    QLineEdit *pConfirmPassEdit = new QLineEdit(&createCredDialog);
    QDialogButtonBox *pButtonBox = new QDialogButtonBox(&createCredDialog);
    QPushButton *pAddButton = nullptr;
    QString strNewUser = "";
    QString strNewPass = "";
    QString strConfirmPass = "";
    QString strVerifiedAdmin = "";
    QString strErrorMsg = "";
    QSqlQuery sqlCheckUser;
    QSqlQuery sqlInsertCred;

    createCredDialog.setWindowTitle("Create Employee Login Credentials");
    createCredDialog.setMinimumWidth(360);

    pUsernameEdit->setPlaceholderText("Enter New Username");
    pPasswordEdit->setPlaceholderText("Enter Password");
    pConfirmPassEdit->setPlaceholderText("Re-enter Password");
    pPasswordEdit->setEchoMode(QLineEdit::Password);
    pConfirmPassEdit->setEchoMode(QLineEdit::Password);

    pAddButton = pButtonBox->addButton("Add", QDialogButtonBox::AcceptRole);
    (void)pButtonBox->addButton(QDialogButtonBox::Cancel);
    pAddButton->setDefault(true);

    formLayout.addRow("Username:", pUsernameEdit);
    formLayout.addRow("Password:", pPasswordEdit);
    formLayout.addRow("Re-enter Password:", pConfirmPassEdit);
    formLayout.addRow(pButtonBox);

    connect(pButtonBox, &QDialogButtonBox::accepted, &createCredDialog, &QDialog::accept);
    connect(pButtonBox, &QDialogButtonBox::rejected, &createCredDialog, &QDialog::reject);

    if(createCredDialog.exec() == QDialog::Accepted)
    {
        strNewUser     = pUsernameEdit->text().trimmed();
        strNewPass     = pPasswordEdit->text();
        strConfirmPass = pConfirmPassEdit->text();

        if((strNewUser.isEmpty() == true) || (strNewPass.isEmpty() == true) || (strConfirmPass.isEmpty() == true))
        {
            ActionLogger::instance().logWarning("Add User credential creation failed: missing fields.");
            QMessageBox::warning(this, "Input Error", "Please enter Username, Password, and Re-enter Password.");
        }
        else if(strNewPass != strConfirmPass)
        {
            ActionLogger::instance().logWarning("Add User failed: password mismatch for '" + strNewUser + "'.");
            QMessageBox::warning(this, "Password Mismatch", "Passwords do not match.");
        }
        else
        {
            sqlCheckUser.prepare("SELECT username FROM emp_credentials WHERE username = :username");
            sqlCheckUser.bindValue(":username", strNewUser);

            if((sqlCheckUser.exec() == true) && (sqlCheckUser.next() == true))
            {
                sqlCheckUser.finish();
                ActionLogger::instance().logWarning("Add User failed: username '" + strNewUser + "' already exists.");
                QMessageBox::warning(this, "Duplicate Username", "Username '" + strNewUser + "' already exists.");
            }
            else
            {
                sqlCheckUser.finish();

                if(VerifyAdminCredentialsPopup(strVerifiedAdmin) == true)
                {
                    sqlInsertCred.prepare("INSERT INTO emp_credentials (username, password, role) "
                                          "VALUES (:username, :password, 'employee')");
                    sqlInsertCred.bindValue(":username", strNewUser);
                    sqlInsertCred.bindValue(":password", strNewPass);

                    if(sqlInsertCred.exec() == true)
                    {
                        sqlInsertCred.finish();
                        ActionLogger::instance().logResultSuccess("Created credentials for '" + strNewUser + "' approved by Admin '" + strVerifiedAdmin + "'.");

                        if(m_pStatusBar != nullptr)
                        {
                            m_pStatusBar->showMessage("Created credentials for " + strNewUser, 4000);
                        }

                        QMessageBox::information(this, "Credentials Created", "Login credentials created successfully for '" + strNewUser + "'.");
                    }
                    else
                    {
                        strErrorMsg = sqlInsertCred.lastError().text();
                        sqlInsertCred.finish();
                        ActionLogger::instance().logResultFailure("Failed to insert credentials: " + strErrorMsg);
                        QMessageBox::critical(this, "Database Error", strErrorMsg);
                    }
                }
            }
        }
    }
    else
    {
        ActionLogger::instance().logInfo("Add User credential dialog cancelled.");
    }
}

/**************************************************************************
// Name                      : on_q_emplistTable_clicked
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Populate form fields on table row selection
// Description               : Fills input controls from the selected row
//                             and disables emp_id spinBox while editing.
**************************************************************************/
void work_area::on_q_emplistTable_clicked(const QModelIndex &rkIndex)
{
    int iRow = 0;
    int iSelectedId = 0;
    QString strSelectedName = "";
    QString strDepartment = "";
    QDate dobDate;
    QDate dojDate;

    if((rkIndex.isValid() == true) && (m_pEmployeeModel != nullptr))
    {
        iRow = rkIndex.row();

        /* Column 0: Sl. No | Column 1: Emp ID | Column 2: Name | Column 3: Dept | Column 4: DOB | Column 6: DOJ */
        iSelectedId     = m_pEmployeeModel->index(iRow, 1).data().toInt();
        strSelectedName = m_pEmployeeModel->index(iRow, 2).data().toString();
        strDepartment   = m_pEmployeeModel->index(iRow, 3).data().toString();
        dobDate         = QDate::fromString(m_pEmployeeModel->index(iRow, 4).data().toString(), "yyyy-MM-dd");
        dojDate         = QDate::fromString(m_pEmployeeModel->index(iRow, 6).data().toString(), "yyyy-MM-dd");

        ui->q_spinBox_empid->setValue(iSelectedId);
        ui->q_spinBox_empid->setEnabled(false);
        ui->q_lineedit_emp_name->setText(strSelectedName);
        ui->q_comboBox_dept->setCurrentText(strDepartment);

        if(dobDate.isValid() == true)
        {
            ui->q_dateEdit_dob->setDate(dobDate);
        }
        if(dojDate.isValid() == true)
        {
            ui->q_dateEdit_doj->setDate(dojDate);
        }

        ActionLogger::instance().logInfo("Selected employee record: ID " + QString::number(iSelectedId) + " (" + strSelectedName + ")");
    }
}

/**************************************************************************
// Name                      : on_pb_add_user_clicked
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Insert new employee into employee_users
// Description               : Clears selection if active; otherwise validates
//                             and inserts new employee record.
**************************************************************************/
void work_area::on_pb_add_user_clicked()
{
    QString strEmpName = "";
    QString strDepartment = "";
    QString strDob = "";
    QString strDoj = "";
    QString strErrorMsg = "";
    int iEmpId = 0;
    QDate dobDate;
    QDate dojDate;
    QSqlQuery sqlInsertEmp;

    if(ui->q_emplistTable->selectionModel()->hasSelection() == true)
    {
        ui->q_emplistTable->clearSelection();
        ClearInputFields();
        ui->q_lineedit_emp_name->setFocus();
        ActionLogger::instance().logInfo("Cleared table selection and enabled ID input for new employee entry.");
    }
    else
    {
        strEmpName    = ui->q_lineedit_emp_name->text().trimmed();
        iEmpId        = ui->q_spinBox_empid->value();
        strDepartment = ui->q_comboBox_dept->currentText().trimmed();
        dobDate       = ui->q_dateEdit_dob->date();
        dojDate       = ui->q_dateEdit_doj->date();
        strDob        = dobDate.toString("yyyy-MM-dd");
        strDoj        = dojDate.toString("yyyy-MM-dd");

        if((strEmpName.isEmpty() == true) || (strDepartment.isEmpty() == true) || (iEmpId <= 0))
        {
            ActionLogger::instance().logWarning("Add Record validation failed: missing Name, ID, or Department.");
            QMessageBox::warning(this, "Input Error", "Please enter Employee Name, valid ID, and Department.");
        }
        else if(dojDate <= dobDate)
        {
            ActionLogger::instance().logWarning("Add Record validation failed: DOJ must be after DOB.");
            QMessageBox::warning(this, "Date Error", "Date of Joining must be later than Date of Birth.");
        }
        else
        {
            if(m_pEmployeeModel != nullptr)
            {
                m_pEmployeeModel->clear();
            }

            sqlInsertEmp.prepare("INSERT INTO employee_users (emp_id, emp_name, department, dob, doj) "
                                 "VALUES (:emp_id, :emp_name, :department, :dob, :doj)");
            sqlInsertEmp.bindValue(":emp_id", iEmpId);
            sqlInsertEmp.bindValue(":emp_name", strEmpName);
            sqlInsertEmp.bindValue(":department", strDepartment);
            sqlInsertEmp.bindValue(":dob", strDob);
            sqlInsertEmp.bindValue(":doj", strDoj);

            if(sqlInsertEmp.exec() == true)
            {
                sqlInsertEmp.finish();

                RecordHistoryLog(iEmpId, "ADDED", "Added employee " + strEmpName + " (" + strDepartment + ")");
                ActionLogger::instance().logResultSuccess("Added employee ID " + QString::number(iEmpId) + " (" + strEmpName + ") by " + m_strLoggedInName);

                if(m_pStatusBar != nullptr)
                {
                    m_pStatusBar->showMessage("Added employee ID " + QString::number(iEmpId), 4000);
                }

                LoadEmployeeTable();
                ClearInputFields();
                ui->q_lineedit_emp_name->setFocus();

                QMessageBox::information(this, "Record Added", "Employee record added successfully.");
            }
            else
            {
                strErrorMsg = sqlInsertEmp.lastError().text();
                sqlInsertEmp.finish();
                LoadEmployeeTable();
                ActionLogger::instance().logResultFailure("Failed to add employee ID " + QString::number(iEmpId) + ": " + strErrorMsg);
                QMessageBox::critical(this, "Insert Error", strErrorMsg);
            }
        }
    }
}

/**************************************************************************
// Name                      : on_pb_update_user_clicked
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Update selected employee in employee_users
// Description               : Updates emp_name, department, dob, and doj
//                             for the selected emp_id and logs history.
**************************************************************************/
void work_area::on_pb_update_user_clicked()
{
    QString strEmpName = "";
    QString strDepartment = "";
    QString strDob = "";
    QString strDoj = "";
    QString strErrorMsg = "";
    int iEmpId = 0;
    QDate dobDate;
    QDate dojDate;
    QSqlQuery sqlUpdate;

    strEmpName    = ui->q_lineedit_emp_name->text().trimmed();
    iEmpId        = ui->q_spinBox_empid->value();
    strDepartment = ui->q_comboBox_dept->currentText().trimmed();
    dobDate       = ui->q_dateEdit_dob->date();
    dojDate       = ui->q_dateEdit_doj->date();
    strDob        = dobDate.toString("yyyy-MM-dd");
    strDoj        = dojDate.toString("yyyy-MM-dd");

    if((strEmpName.isEmpty() == true) || (strDepartment.isEmpty() == true) || (iEmpId <= 0))
    {
        ActionLogger::instance().logWarning("Update Record validation failed: missing fields.");
        QMessageBox::warning(this, "Update Error", "Select a valid record and ensure all fields are filled.");
    }
    else if(dojDate <= dobDate)
    {
        ActionLogger::instance().logWarning("Update Record validation failed: DOJ must be after DOB.");
        QMessageBox::warning(this, "Date Error", "Date of Joining must be later than Date of Birth.");
    }
    else
    {
        if(m_pEmployeeModel != nullptr)
        {
            m_pEmployeeModel->clear();
        }

        sqlUpdate.prepare("UPDATE employee_users "
                          "SET emp_name = :emp_name, department = :department, dob = :dob, doj = :doj "
                          "WHERE emp_id = :emp_id");
        sqlUpdate.bindValue(":emp_name", strEmpName);
        sqlUpdate.bindValue(":department", strDepartment);
        sqlUpdate.bindValue(":dob", strDob);
        sqlUpdate.bindValue(":doj", strDoj);
        sqlUpdate.bindValue(":emp_id", iEmpId);

        if(sqlUpdate.exec() == true)
        {
            if(sqlUpdate.numRowsAffected() > 0)
            {
                sqlUpdate.finish();
                RecordHistoryLog(iEmpId,
                                 "UPDATED",
                                 "Updated Name=" + strEmpName + ", Dept=" + strDepartment + ", DOB=" + strDob + ", DOJ=" + strDoj);
                ActionLogger::instance().logResultSuccess("Updated record ID " + QString::number(iEmpId) + " (" + strEmpName + ") by " + m_strLoggedInName);

                if(m_pStatusBar != nullptr)
                {
                    m_pStatusBar->showMessage("Updated record ID " + QString::number(iEmpId), 4000);
                }

                LoadEmployeeTable();
                QMessageBox::information(this, "Update Successful", "Record details updated successfully.");
            }
            else
            {
                sqlUpdate.finish();
                LoadEmployeeTable();
                ActionLogger::instance().logResultFailure("Update failed: ID " + QString::number(iEmpId) + " not found.");
                QMessageBox::warning(this, "Update Failed", "No record found with ID " + QString::number(iEmpId) + ".");
            }
        }
        else
        {
            strErrorMsg = sqlUpdate.lastError().text();
            sqlUpdate.finish();
            LoadEmployeeTable();
            ActionLogger::instance().logResultFailure("Failed to update record ID " + QString::number(iEmpId) + ": " + strErrorMsg);
            QMessageBox::critical(this, "Update Error", strErrorMsg);
        }
    }
}

/**************************************************************************
// Name                      : on_pb_delete_user_clicked
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Delete employee record with Admin verification
// Description               : Checks admin role, verifies admin password,
//                             deletes record from employee_users, and logs.
**************************************************************************/
void work_area::on_pb_delete_user_clicked()
{
    QString strEmpName = "";
    QString strVerifiedAdmin = "";
    QString strErrorMsg = "";
    int iEmpId = 0;
    QSqlQuery sqlDeleteEmp;

    if(m_strLoggedInRole != "admin")
    {
        ActionLogger::instance().logWarning("Unauthorized Delete attempt by " + m_strLoggedInName);
        QMessageBox::warning(this, "Access Denied", "Only Admins can delete records.");
    }
    else
    {
        iEmpId     = ui->q_spinBox_empid->value();
        strEmpName = ui->q_lineedit_emp_name->text().trimmed();

        if(iEmpId <= 0)
        {
            ActionLogger::instance().logWarning("Delete attempted without selecting a valid ID.");
            QMessageBox::warning(this, "Delete Error", "Please select a valid record to delete.");
        }
        else if(VerifyAdminCredentialsPopup(strVerifiedAdmin) == true)
        {
            if(m_pEmployeeModel != nullptr)
            {
                m_pEmployeeModel->clear();
            }

            sqlDeleteEmp.prepare("DELETE FROM employee_users WHERE emp_id = :emp_id");
            sqlDeleteEmp.bindValue(":emp_id", iEmpId);

            if(sqlDeleteEmp.exec() == true)
            {
                if(sqlDeleteEmp.numRowsAffected() > 0)
                {
                    sqlDeleteEmp.finish();
                    RecordHistoryLog(iEmpId,
                                     "DELETED",
                                     "Deleted record " + strEmpName + " (Verified Admin: " + strVerifiedAdmin + ")");
                    ActionLogger::instance().logResultSuccess("Deleted record ID " + QString::number(iEmpId) + " (" + strEmpName + ") verified by Admin '" + strVerifiedAdmin + "'.");

                    if(m_pStatusBar != nullptr)
                    {
                        m_pStatusBar->showMessage("Deleted record ID " + QString::number(iEmpId), 4000);
                    }

                    LoadEmployeeTable();
                    ClearInputFields();
                    QMessageBox::information(this, "Deleted", "Record removed successfully.");
                }
                else
                {
                    sqlDeleteEmp.finish();
                    LoadEmployeeTable();
                    ActionLogger::instance().logResultFailure("Delete failed: ID " + QString::number(iEmpId) + " does not exist.");
                    QMessageBox::warning(this, "Delete Failed", "ID " + QString::number(iEmpId) + " does not exist.");
                }
            }
            else
            {
                strErrorMsg = sqlDeleteEmp.lastError().text();
                sqlDeleteEmp.finish();
                LoadEmployeeTable();
                ActionLogger::instance().logResultFailure("Failed to delete record ID " + QString::number(iEmpId) + ": " + strErrorMsg);
                QMessageBox::critical(this, "Delete Error", strErrorMsg);
            }
        }
    }
}

/**************************************************************************
// Name                      : on_pb_changes_ViewHistory_clicked
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Display audit history for selected emp_id
// Description               : Queries employee_history for selected ID
//                             and displays chronological change entries.
**************************************************************************/
void work_area::on_pb_changes_ViewHistory_clicked()
{
    QString strHistoryLog = "";
    QString strErrorMsg = "";
    int iEmpId = ui->q_spinBox_empid->value();
    QSqlQuery sqlHistory;

    if(iEmpId <= 0)
    {
        ActionLogger::instance().logWarning("View History clicked without selecting a record.");
        QMessageBox::warning(this, "View History", "Please select a record from the table first to view history.");
    }
    else
    {
        sqlHistory.prepare("SELECT timestamp, action_type, change_details, changed_by "
                           "FROM employee_history WHERE emp_id = :emp_id ORDER BY history_id DESC");
        sqlHistory.bindValue(":emp_id", iEmpId);

        if(sqlHistory.exec() == true)
        {
            while(sqlHistory.next() == true)
            {
                strHistoryLog += "[" + sqlHistory.value("timestamp").toString() + "] "
                                 + sqlHistory.value("action_type").toString() + "\n"
                                 + "Details : " + sqlHistory.value("change_details").toString() + "\n"
                                 + "By      : " + sqlHistory.value("changed_by").toString() + "\n"
                                 + "--------------------------------------------------\n";
            }

            sqlHistory.finish();

            if(strHistoryLog.isEmpty() == true)
            {
                strHistoryLog = "No recorded activity history found for ID " + QString::number(iEmpId) + ".";
            }

            ActionLogger::instance().logInfo("Viewed audit history for ID " + QString::number(iEmpId) + " by " + m_strLoggedInName);
            QMessageBox::information(this, "Activity History - ID " + QString::number(iEmpId), strHistoryLog);
        }
        else
        {
            strErrorMsg = sqlHistory.lastError().text();
            sqlHistory.finish();
            ActionLogger::instance().logError("History query failed for ID " + QString::number(iEmpId) + ": " + strErrorMsg);
            QMessageBox::critical(this, "History Query Error", strErrorMsg);
        }
    }
}

/**************************************************************************
// Name                      : on_pb_exportToExcel_clicked
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Export table data to Excel-compatible CSV
// Description               : Exports all rows and headers from
//                             q_emplistTable to a UTF-8 CSV file.
**************************************************************************/
void work_area::on_pb_exportToExcel_clicked()
{
    int iRowCount = 0;
    int iColCount = 0;
    int iRow = 0;
    int iCol = 0;
    QString strDefaultFileName = "";
    QString strSavePath = "";
    QString strCellText = "";
    QStringList strlRowCells;
    QFile outFile;
    QTextStream outStream;

    if(m_pEmployeeModel == nullptr)
    {
        ActionLogger::instance().logError("Export failed: table model is null.");
        QMessageBox::critical(this, "Export Error", "Unable to access table data.");
    }
    else
    {
        iRowCount = m_pEmployeeModel->rowCount();
        iColCount = m_pEmployeeModel->columnCount();

        if(iRowCount <= 0)
        {
            ActionLogger::instance().logWarning("Export skipped: table has no records.");
            QMessageBox::warning(this, "Export Empty", "No records available to export.");
        }
        else
        {
            strDefaultFileName = "Employee_List_" + QDateTime::currentDateTime().toString("dd-MM-yyyy_HH-mm-ss") + ".csv";
            strSavePath = QFileDialog::getSaveFileName(this,
                                                       "Export List to Excel",
                                                       strDefaultFileName,
                                                       "Excel CSV File (*.csv);;All Files (*.*)");

            if(strSavePath.isEmpty() == true)
            {
                ActionLogger::instance().logInfo("Table export cancelled by user.");
            }
            else
            {
                outFile.setFileName(strSavePath);
                if(outFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate) == true)
                {
                    outStream.setDevice(&outFile);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
                    outStream.setEncoding(QStringConverter::Utf8);
#else
                    outStream.setCodec("UTF-8");
#endif

                    strlRowCells.clear();
                    for(iCol = 0; iCol < iColCount; ++iCol)
                    {
                        strCellText = m_pEmployeeModel->headerData(iCol, Qt::Horizontal).toString();
                        strCellText.replace("\"", "\"\"");
                        strlRowCells.append("\"" + strCellText + "\"");
                    }
                    outStream << strlRowCells.join(",") << "\n";

                    for(iRow = 0; iRow < iRowCount; ++iRow)
                    {
                        strlRowCells.clear();
                        for(iCol = 0; iCol < iColCount; ++iCol)
                        {
                            strCellText = m_pEmployeeModel->index(iRow, iCol).data().toString();
                            strCellText.replace("\"", "\"\"");
                            strlRowCells.append("\"" + strCellText + "\"");
                        }
                        outStream << strlRowCells.join(",") << "\n";
                    }

                    outStream.flush();
                    outFile.close();

                    if(m_pStatusBar != nullptr)
                    {
                        m_pStatusBar->showMessage("Exported " + QString::number(iRowCount) + " records to CSV", 4000);
                    }

                    ActionLogger::instance().logResultSuccess("Exported " + QString::number(iRowCount) + " records to '" + strSavePath + "' by " + m_strLoggedInName);
                    QMessageBox::information(this,
                                             "Export Successful",
                                             "List exported successfully to:\n" + strSavePath);
                }
                else
                {
                    ActionLogger::instance().logResultFailure("Failed to open export file: " + outFile.errorString());
                    QMessageBox::critical(this, "Export Error", "Unable to write file:\n" + outFile.errorString());
                }
            }
        }
    }
}

/**************************************************************************
// Name                      : ClearInputFields
// Author                    : Saravanan
// Global Variables affected : None
// Created Date              : 03-12-2026
// Revision Date             : 03-12-2026
// Reason for Revising       : Reset all input widgets to defaults
// Description               : Clears name, unlocks emp_id spinBox, and
//                             resets department, DOB, and DOJ controls.
**************************************************************************/
void work_area::ClearInputFields(void)
{
    ui->q_lineedit_emp_name->clear();
    ui->q_spinBox_empid->setEnabled(true);
    ui->q_spinBox_empid->setValue(1);
    ui->q_comboBox_dept->setCurrentIndex(0);
    ui->q_dateEdit_dob->setDate(QDate(2000, 1, 1));
    ui->q_dateEdit_doj->setDate(QDate::currentDate());
}