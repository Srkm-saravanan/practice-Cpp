/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QDialogButtonBox *Q_buttonBox;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QLabel *q_lb_username;
    QLineEdit *q_lineedit_username;
    QHBoxLayout *horizontalLayout;
    QLabel *q_lbl_password;
    QLineEdit *q_lineedit_password;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(590, 264);
        MainWindow->setMinimumSize(QSize(590, 210));
        MainWindow->setStyleSheet(QString::fromUtf8("background-color: white;\n"
""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        Q_buttonBox = new QDialogButtonBox(centralwidget);
        Q_buttonBox->setObjectName("Q_buttonBox");
        Q_buttonBox->setGeometry(QRect(200, 150, 174, 34));
        Q_buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(31, 31, 501, 91));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        q_lb_username = new QLabel(widget);
        q_lb_username->setObjectName("q_lb_username");
        QFont font;
        font.setPointSize(22);
        font.setBold(true);
        q_lb_username->setFont(font);

        horizontalLayout_2->addWidget(q_lb_username);

        q_lineedit_username = new QLineEdit(widget);
        q_lineedit_username->setObjectName("q_lineedit_username");
        q_lineedit_username->setMinimumSize(QSize(200, 30));

        horizontalLayout_2->addWidget(q_lineedit_username);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        q_lbl_password = new QLabel(widget);
        q_lbl_password->setObjectName("q_lbl_password");
        q_lbl_password->setFont(font);

        horizontalLayout->addWidget(q_lbl_password);

        q_lineedit_password = new QLineEdit(widget);
        q_lineedit_password->setObjectName("q_lineedit_password");
        q_lineedit_password->setMinimumSize(QSize(200, 30));

        horizontalLayout->addWidget(q_lineedit_password);


        verticalLayout->addLayout(horizontalLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        q_lb_username->setText(QCoreApplication::translate("MainWindow", "UserName", nullptr));
        q_lbl_password->setText(QCoreApplication::translate("MainWindow", "Password", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
