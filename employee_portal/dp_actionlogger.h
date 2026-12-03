/**************************************************************************
 * File Name   : dp_actionlogger.h
 * Author      : Manoj Loganathan
 * Created Date: 19 Nov, 2025
 * Description : This file contains Singleton class managing real-time
 *               action logging class declaration
 **************************************************************************/
/**************************************************************************
 * Company Name: Data Patterns (India) Limited
 * Address     : Plot # H9, Fourth Main Road, SIPCOT IT Park, Siruseri,
 *               Off Rajiv Gandhi Salai (OMR), Pudupakkam P.O.,
 *               Chennai-603103 | India
 * Email       : support@datapatterns.co.in
 * Website     : http://www.datapatternsindia.com
 * Phone       : +91-44-4741-4000
 * FAX         : +91-44-4741-4444
 * Copyright   : Copyright © 2025 Data Patterns (India) Limited All Rights Reserved.
 **************************************************************************/

#ifndef ACTIONLOGGER_H
#define ACTIONLOGGER_H

#include <QObject>
#include <QTextEdit>
#include <QFont>
#include <QFile>
#include <QTextStream>
#include <QString>
#include <QMutex>

class ActionLogger : public QObject {
    Q_OBJECT

public:
    enum LogType {
        INFO,
        DEBUG_LOG,
        WARNING,
        ERROR_LOG,
        DEBUG_DATA,
        RESULT_SUCCESS,
        RESULT_FAILURE
    };

    // Singleton pattern
    static ActionLogger& instance();

    // Initialize logger with the text edit widget
    void initialize(QTextEdit* logWidget, QFont& font);

    // Logging functions
    void log(LogType type, const QString& message);
    void logInfo(const QString& message);
    void logDebug(const QString& message);
    void logWarning(const QString& message);
    void logError(const QString& message);
    void logDebugData(const QString& message);
    void logResultSuccess(const QString& message);
    void logResultFailure(const QString& message);
    void clearLog();

    // Enable/disable debug logs
    void setDebugEnabled(bool enabled);
    bool isDebugEnabled() const;

signals:
    void logMessageAdded(const QString& formattedMessage, ActionLogger::LogType type);
    void logRequested(const QString& timestamp, const QString& typeStr, const QString& message, ActionLogger::LogType type);

private slots:
    void handleLogUpdate(const QString& timestamp, const QString& typeStr, const QString& message, ActionLogger::LogType type);

private:
    ActionLogger();
    ~ActionLogger();

    // Delete copy constructor and assignment operator
    ActionLogger(const ActionLogger&) = delete;
    ActionLogger& operator=(const ActionLogger&) = delete;

    QString formatLogMessage(LogType type, const QString& message);
    QString getLogTypeString(LogType type);
    QString getLogTypeColor(LogType type);
    void writeToFile(const QString& message);
    void initializeLogFile();

    QTextEdit* m_logWidget;
    QFile* m_logFile;
    QTextStream* m_logStream;
    QString m_logFilePath;
    bool m_debugEnabled;
    QMutex m_mutex;
};

#endif // ACTIONLOGGER_H