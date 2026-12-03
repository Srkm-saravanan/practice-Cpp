/********************************************************************************
** Form generated from reading UI file 'work_area.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WORK_AREA_H
#define UI_WORK_AREA_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_work_area
{
public:
    QPushButton *pb_add_user;
    QPushButton *pb_update_user;
    QPushButton *pb_changes_ViewHistory;
    QPushButton *pb_delete_user;
    QTextEdit *q_textedit_actionlogger;
    QLabel *q_lbl_header_name_title;
    QTableView *q_emplistTable;
    QPushButton *pb_exportToExcel;
    QWidget *widget;
    QGridLayout *gridLayout_2;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *q_lineedit_emp_name;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_2;
    QComboBox *q_comboBox_dept;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_3;
    QSpinBox *q_spinBox_empid;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_6;
    QDateEdit *q_dateEdit_dob;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_7;
    QDateEdit *q_dateEdit_doj;

    void setupUi(QWidget *work_area)
    {
        if (work_area->objectName().isEmpty())
            work_area->setObjectName("work_area");
        work_area->resize(654, 458);
        work_area->setStyleSheet(QString::fromUtf8("background-color: grey;\n"
""));
        pb_add_user = new QPushButton(work_area);
        pb_add_user->setObjectName("pb_add_user");
        pb_add_user->setGeometry(QRect(550, 20, 101, 61));
        pb_update_user = new QPushButton(work_area);
        pb_update_user->setObjectName("pb_update_user");
        pb_update_user->setGeometry(QRect(550, 90, 101, 61));
        pb_changes_ViewHistory = new QPushButton(work_area);
        pb_changes_ViewHistory->setObjectName("pb_changes_ViewHistory");
        pb_changes_ViewHistory->setGeometry(QRect(550, 230, 101, 61));
        pb_delete_user = new QPushButton(work_area);
        pb_delete_user->setObjectName("pb_delete_user");
        pb_delete_user->setGeometry(QRect(550, 160, 101, 61));
        q_textedit_actionlogger = new QTextEdit(work_area);
        q_textedit_actionlogger->setObjectName("q_textedit_actionlogger");
        q_textedit_actionlogger->setGeometry(QRect(10, 370, 511, 83));
        q_lbl_header_name_title = new QLabel(work_area);
        q_lbl_header_name_title->setObjectName("q_lbl_header_name_title");
        q_lbl_header_name_title->setGeometry(QRect(10, 10, 491, 18));
        q_emplistTable = new QTableView(work_area);
        q_emplistTable->setObjectName("q_emplistTable");
        q_emplistTable->setGeometry(QRect(10, 190, 511, 141));
        pb_exportToExcel = new QPushButton(work_area);
        pb_exportToExcel->setObjectName("pb_exportToExcel");
        pb_exportToExcel->setGeometry(QRect(550, 300, 101, 61));
        widget = new QWidget(work_area);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(10, 40, 508, 142));
        gridLayout_2 = new QGridLayout(widget);
        gridLayout_2->setObjectName("gridLayout_2");
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(widget);
        label->setObjectName("label");
        label->setMinimumSize(QSize(100, 40));
        QFont font;
        font.setPointSize(20);
        label->setFont(font);

        horizontalLayout->addWidget(label);

        q_lineedit_emp_name = new QLineEdit(widget);
        q_lineedit_emp_name->setObjectName("q_lineedit_emp_name");

        horizontalLayout->addWidget(q_lineedit_emp_name);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_2 = new QLabel(widget);
        label_2->setObjectName("label_2");
        label_2->setMinimumSize(QSize(160, 40));
        label_2->setFont(font);

        horizontalLayout_3->addWidget(label_2);

        q_comboBox_dept = new QComboBox(widget);
        q_comboBox_dept->setObjectName("q_comboBox_dept");

        horizontalLayout_3->addWidget(q_comboBox_dept);


        gridLayout->addLayout(horizontalLayout_3, 0, 1, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_3 = new QLabel(widget);
        label_3->setObjectName("label_3");
        label_3->setMinimumSize(QSize(100, 40));
        label_3->setFont(font);

        horizontalLayout_2->addWidget(label_3);

        q_spinBox_empid = new QSpinBox(widget);
        q_spinBox_empid->setObjectName("q_spinBox_empid");

        horizontalLayout_2->addWidget(q_spinBox_empid);


        gridLayout->addLayout(horizontalLayout_2, 1, 0, 1, 1);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_6 = new QLabel(widget);
        label_6->setObjectName("label_6");
        label_6->setMinimumSize(QSize(100, 40));
        QFont font1;
        font1.setPointSize(12);
        label_6->setFont(font1);

        horizontalLayout_4->addWidget(label_6);

        q_dateEdit_dob = new QDateEdit(widget);
        q_dateEdit_dob->setObjectName("q_dateEdit_dob");

        horizontalLayout_4->addWidget(q_dateEdit_dob);


        gridLayout->addLayout(horizontalLayout_4, 1, 1, 1, 1);


        gridLayout_2->addLayout(gridLayout, 0, 0, 1, 1);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        label_7 = new QLabel(widget);
        label_7->setObjectName("label_7");
        label_7->setMinimumSize(QSize(100, 40));
        label_7->setFont(font1);

        horizontalLayout_5->addWidget(label_7);

        q_dateEdit_doj = new QDateEdit(widget);
        q_dateEdit_doj->setObjectName("q_dateEdit_doj");

        horizontalLayout_5->addWidget(q_dateEdit_doj);


        gridLayout_2->addLayout(horizontalLayout_5, 1, 0, 1, 1);


        retranslateUi(work_area);

        QMetaObject::connectSlotsByName(work_area);
    } // setupUi

    void retranslateUi(QWidget *work_area)
    {
        work_area->setWindowTitle(QCoreApplication::translate("work_area", "Form", nullptr));
        pb_add_user->setText(QCoreApplication::translate("work_area", "Add", nullptr));
        pb_update_user->setText(QCoreApplication::translate("work_area", "update", nullptr));
        pb_changes_ViewHistory->setText(QCoreApplication::translate("work_area", "View History", nullptr));
        pb_delete_user->setText(QCoreApplication::translate("work_area", "Delete", nullptr));
        q_lbl_header_name_title->setText(QCoreApplication::translate("work_area", "Hello", nullptr));
        pb_exportToExcel->setText(QCoreApplication::translate("work_area", "View History", nullptr));
        label->setText(QCoreApplication::translate("work_area", " Name", nullptr));
        label_2->setText(QCoreApplication::translate("work_area", "Department", nullptr));
        label_3->setText(QCoreApplication::translate("work_area", "Id", nullptr));
        label_6->setText(QCoreApplication::translate("work_area", "Date of Birth", nullptr));
        label_7->setText(QCoreApplication::translate("work_area", "Date of joining", nullptr));
    } // retranslateUi

};

namespace Ui {
    class work_area: public Ui_work_area {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WORK_AREA_H
