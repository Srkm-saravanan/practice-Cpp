/**************************************************************************
 * File Name    :   dp_actionlogger.cpp
 * Author       :   Manoj Loganathan
 * Created Date :   1 Dec, 2025
 * Description  :   This file contains Singleton class managing real-time
                    action logging class definition
**************************************************************************/

/**************************************************************************
 * Company Name :   Data Patterns (India) Limited
 * Address      :   Plot # H9, Fourth Main Road, SIPCOT IT Park, Siruseri,
                    Off Rajiv Gandhi Salai (OMR), Pudupakkam P.O.,
                    Chennai-603103 | India
 * Email        :   support@datapatterns.co.in
 * Website      :   http://www.datapatternsindia.com
 * Phone        :   +91-44-4741-4000
 * FAX          :   +91-44-4741-4444
 * Copyright    :   Copyright © 2025 Data Patterns (India) Limited
                    All Rights Reserved.
**************************************************************************/

#include "dp_actionlogger.h"
#include <QDir>
#include <QTextCharFormat>
#include <QTextCursor>
#include <QScrollBar>
#include <QMutexLocker>

/**************************************************************************
 * Name                      : instance
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Returns the singleton instance of the
                               ActionLogger class.
**************************************************************************/
/**
 * @brief	This function provides global access to the logging mechanism.
 *
 * @param[in]	NA
 *
 * @return	Reference to the single CActionLogger instance.
 **************************************************************************/
ActionLogger& ActionLogger::instance()
{
    static ActionLogger instance;
    return instance;
}

/**************************************************************************
 * Name                      : CActionLogger
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Private constructor (Singleton pattern).
**************************************************************************/
/**
 * @brief	Private constructor (Singleton pattern).
 *
 * @param[in]	NA
 *
 * @return	NA
 **************************************************************************/
ActionLogger::ActionLogger()
    : m_logWidget(nullptr)
    , m_logFile(nullptr)
    , m_logStream(nullptr)
    , m_debugEnabled(false)
{
    initializeLogFile();

    // Ensure signal-slot connection is set up
    connect(this, &ActionLogger::logRequested, this, &ActionLogger::handleLogUpdate, Qt::AutoConnection);
}

/**************************************************************************
 * Name                      : ~CActionLogger
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Private destructor (Singleton pattern).
                               Cleans up file resources.
**************************************************************************/
/**
 * @brief Private destructor (Singleton pattern). Cleans up file resources.
 *
 * @param[in]	NA
 *
 * @return	NA
 **************************************************************************/
ActionLogger::~ActionLogger()
{
    if (m_logStream) {
        delete m_logStream;
        m_logStream = nullptr;
    }
    if (m_logFile) {
        if (m_logFile->isOpen()) {
            m_logFile->close();
        }
        delete m_logFile;
        m_logFile = nullptr;
    }
}

/**************************************************************************
 * Name                      : initialize
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Initializes the logger, setting up the UI
                               widget, log file, and applying the
                               specified font.
**************************************************************************/
/**
 * @brief Initializes the logger, setting up the UI widget, log file, and applying the specified font.
 *
 * @param[in] in_pLogWidget Pointer to the QTextEdit widget for log display.
 *
 * @param[in] in_rFont: Reference to the QFont object to apply to the log widget.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::initialize(QTextEdit* logWidget, QFont &font)
{
    m_logWidget = logWidget;
    if (m_logWidget) {
        m_logWidget->setReadOnly(true);
        m_logWidget->setFont(font);
    }
}

/**************************************************************************
 * Name                      : InitializeLogFile
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Opens or creates the log file and sets up
                               the QTextStream.
**************************************************************************/
/**
 * @brief Opens or creates the log file and sets up the QTextStream.
 *
 * @param[in] NA
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::initializeLogFile()
{
    // Create Action_logs directory if it doesn't exist
    QDir dir;
    if (!dir.exists("Action_logs")) {
        dir.mkpath("Action_logs");
    }

    // Create log file with timestamp
    QDateTime now = QDateTime::currentDateTime();
    QString fileName = now.toString("dd-MM-yyyy_HH-mm-ss") + "_Action_log.txt";
    m_logFilePath = "Action_logs/" + fileName;

    m_logFile = new QFile(m_logFilePath);
    if (m_logFile->open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Append)) {
        m_logStream = new QTextStream(m_logFile);

        //NOTE: Supports for QT version 6 and below
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QStringConverter>
        m_logStream->setEncoding(QStringConverter::Utf8);
#else
        m_logStream->setCodec("UTF-8");  // Qt 5 way
#endif

        // Write header
        *m_logStream << "============================================\n";
        *m_logStream << "Application Log Started: " << now.toString("dd-MM-yyyy HH:mm:ss") << "\n";
        *m_logStream << "============================================\n";
        m_logStream->flush();
    }
}

/**************************************************************************
 * Name                      : SetDebugEnabled
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Enables or disables debug logging functionality.
**************************************************************************/
/**
 * @brief Enables or disables debug logging functionality.
 *
 * @param[in] in_bEnabled: Boolean flag, true to enable debug logs.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::setDebugEnabled(bool enabled)
{
    m_debugEnabled = enabled;
}

/**************************************************************************
 * Name                      : IsDebugEnabled
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Checks the current status of debug logging.
**************************************************************************/
/**
 * @brief Checks the current status of debug logging.
 *
 * @param[in] in_bEnabled: Boolean flag, true to enable debug logs.
 *
 * @return	True if debug logging is currently enabled otherwise False.
 **************************************************************************/
bool ActionLogger::isDebugEnabled() const
{
    return m_debugEnabled;
}

/**************************************************************************
 * Name                      : log
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : The main logging function. Formats the
                               message, writes to file, and emits a signal
                               for UI update.
**************************************************************************/
/**
 * @brief The main logging function. Formats the message, writes to file, and emits a signal for UI update.
 *
 * @param[in] in_eType: Log severity/type (see ELogType).
 *
 * @param[in] in_rMessage: Reference to the message string to be logged.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::log(LogType type, const QString& message)
{
//    QMutexLocker locker(&m_mutex);

//    // Filter debug messages based on configuration
//    if ((type == DEBUG_LOG || type == DEBUG_DATA) && !m_debugEnabled) {
//        return;
//    }

//    QString formattedMessage = formatLogMessage(type, message);

//    // Write to file
//    writeToFile(formattedMessage);

//    // Update UI widget
//    if (m_logWidget) {
//        emit logMessageAdded(formattedMessage, type);

//        QTextCursor cursor = m_logWidget->textCursor();
//        cursor.movePosition(QTextCursor::End);

//        // Parse the formatted message to apply color only to log type
//        QString timestamp = formattedMessage.section(" - ", 0, 0);
//        QString logTypeStr = formattedMessage.section(" - ", 1, 1);
//        QString msgContent = formattedMessage.section(" - ", 2);

//        // Insert timestamp
//        cursor.insertText(timestamp + " - ");

//        // Insert log type with color
//        QTextCharFormat format;
//        format.setForeground(QColor(getLogTypeColor(type)));
//        cursor.setCharFormat(format);
//        cursor.insertText(logTypeStr);

//        // Insert message with default color
//        format.setForeground(QColor("#FFFFFF"));    //NOTE: Change default foreground/text color here for the action log
//        cursor.setCharFormat(format);
//        cursor.insertText(" - " + msgContent + "\n");

//        // Auto-scroll to bottom
//        m_logWidget->verticalScrollBar()->setValue(
//                    m_logWidget->verticalScrollBar()->maximum()
//                    );
//    }

    QMutexLocker locker(&m_mutex);

        if ((type == DEBUG_LOG || type == DEBUG_DATA) && !m_debugEnabled) {
            return;
        }

        // 1. Prepare data
        QDateTime now = QDateTime::currentDateTime();
        QString timestamp = now.toString("[dd-MM-yyyy HH:mm:ss]");
        QString logTypeStr = getLogTypeString(type);
        QString formattedFileMsg = QString("%1 - [%2] - %3").arg(timestamp, logTypeStr, message);

        // 2. Thread-safe File I/O
        writeToFile(formattedFileMsg);

        // 3. Request UI update via Signal (Thread-safe)
        if (m_logWidget) {
            emit logRequested(timestamp, logTypeStr, message, type);
        }
}

/**************************************************************************
 * Name                      : formatLogMessage
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Generates the timestamped and color-coded message string.
**************************************************************************/
/**
 * @brief Generates the timestamped and color-coded message string.
 *
 * @param[in] in_eType: Log severity/type (see ELogType).
 *
 * @param[in] in_rMessage: The raw message string.
 *
 * @return	The formatted HTML string.
 **************************************************************************/
QString ActionLogger::formatLogMessage(LogType type, const QString& message)
{
    QDateTime now = QDateTime::currentDateTime();
    QString timestamp = now.toString("[dd-MM-yyyy HH:mm:ss]");
    QString logTypeStr = getLogTypeString(type);

    return QString("%1 - [%2] - %3").arg(timestamp, logTypeStr, message);
}

/**************************************************************************
 * Name                      : getLogTypeString
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Converts ELogType to its string representation (e.g., "INFO").
**************************************************************************/
/**
 * @brief Converts ELogType to its string representation (e.g., "INFO").
 *
 * @param[in] in_eType: Log severity/type (see ELogType).
 *
 * @return	String representation of the log type.
 **************************************************************************/
QString ActionLogger::getLogTypeString(LogType type)
{
    switch (type) {
    case INFO:              return "INFO";
    case DEBUG_LOG:         return "DEBUG";
    case WARNING:           return "WARNING";
    case ERROR_LOG:         return "ERROR";
    case DEBUG_DATA:        return "DEBUG_DATA";
    case RESULT_SUCCESS:    return "RESULT-SUCCESS";
    case RESULT_FAILURE:    return "RESULT-FAILURE";
    default:                return "UNKNOWN";
    }
}

/**************************************************************************
 * Name                      : getLogTypeColor
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Returns the HTML color code for the log type.
**************************************************************************/
/**
 * @brief Returns the HTML color code for the log type.
 *
 * @param[in] in_eType: Log severity/type (see ELogType).
 *
 * @return	HTML color code string.
 **************************************************************************/
QString ActionLogger::getLogTypeColor(LogType type)
{
    switch (type) {
    case INFO:              return "#3498DB"; // Blue
    case DEBUG_LOG:         return "#00CED1"; // Dark Turquoise (Cyan)
    case WARNING:           return "#F1C40F"; // Yellow
    case ERROR_LOG:         return "#E74C3C"; // Red
    case DEBUG_DATA:        return "#48D1CC"; // Medium Turquoise (Cyan variant)
    case RESULT_SUCCESS:    return "#2ECC71"; // Green
    case RESULT_FAILURE:    return "#E74C3C"; // Red
    default:                return "#FFFFFF"; // White
    }
}

/**************************************************************************
 * Name                      : writeToFile
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Writes the final log message to the persistent log file.
**************************************************************************/
/**
 * @brief Writes the final log message to the persistent log file.
 *
 * @param[in] in_rMessage: The final message string to write.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::writeToFile(const QString& message)
{
    if (m_logStream) {
        // Write plain text without color codes to file
        *m_logStream << message << "\n";
        m_logStream->flush();
    }
}

/**************************************************************************
 * Name                      : logInfo
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Convenience function for logging informational messages.
**************************************************************************/
/**
 * @brief Convenience function for logging informational messages.
 *
 * @param[in] in_rMessage: Reference to the message string.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::logInfo(const QString& message)
{
    log(INFO, message);
}

/**************************************************************************
 * Name                      : logDebug
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Convenience function for logging debug messages.
                               Only logged if debugging is enabled.
**************************************************************************/
/**
 * @brief Convenience function for logging debug messages. Only logged if debugging is enabled.
 *
 * @param[in] in_rMessage: Reference to the message string.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::logDebug(const QString& message)
{
    log(DEBUG_LOG, message);
}

/**************************************************************************
 * Name                      : logWarning
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Convenience function for logging warning messages.
**************************************************************************/
/**
 * @brief Convenience function for logging warning messages.
 *
 * @param[in] in_rMessage: Reference to the message string.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::logWarning(const QString& message)
{
    log(WARNING, message);
}

/**************************************************************************
 * Name                      : logError
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Convenience function for logging error
                               messages (critical failures).
**************************************************************************/
/**
 * @brief Convenience function for logging error messages (critical failures).
 *
 * @param[in] in_rMessage: Reference to the message string.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::logError(const QString& message)
{
    log(ERROR_LOG, message);
}

/**************************************************************************
 * Name                      : logDebugData
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Convenience function for logging raw data/hex dumps.
**************************************************************************/
/**
 * @brief Convenience function for logging raw data/hex dumps.
 *
 * @param[in] in_rMessage: Reference to the message string (raw data representation).
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::logDebugData(const QString& message)
{
    log(DEBUG_DATA, message);
}

/**************************************************************************
 * Name                      : logResultSuccess
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Convenience function for logging successful operations.
**************************************************************************/
/**
 * @brief Convenience function for logging error messages (critical failures).
 *
 * @param[in] in_rMessage: Reference to the message string.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::logResultSuccess(const QString& message)
{
    log(RESULT_SUCCESS, message);
}

/**************************************************************************
 * Name                      : logResultFailure
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Convenience function for logging failed
                               transactions/results.
**************************************************************************/
/**
 * @brief Convenience function for logging failed transactions/results.
 *
 * @param[in] in_rMessage: Reference to the message string.
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::logResultFailure(const QString& message)
{
    log(RESULT_FAILURE, message);
}

/**************************************************************************
 * Name                      : clearLog
 * Author                    : Manoj Loganathan
 * Global Variables affected : NIL
 * Created Date              : 1 Dec, 2025
 * Revision Date             : NIL
 * Reason for Revising       : NLL
 * Description               : Clears the displayed log content in the UI widget.
**************************************************************************/
/**
 * @brief Clears the displayed log content in the UI widget.
 *
 * @param[in] NA
 *
 * @return	NA
 **************************************************************************/
void ActionLogger::clearLog()
{
    m_logWidget->clear();
}

void ActionLogger::handleLogUpdate(const QString& timestamp, const QString& typeStr, const QString& message, ActionLogger::LogType type)
{
    if (!m_logWidget) return;

    QTextCursor cursor = m_logWidget->textCursor();
    cursor.movePosition(QTextCursor::End);

    // Insert timestamp
    QTextCharFormat format;
    format.setForeground(QColor("#FFFFFF")); // Default color for timestamp
    cursor.setCharFormat(format);
    cursor.insertText(timestamp + " - ");

    // Insert log type with specific color
    format.setForeground(QColor(getLogTypeColor(type)));
    cursor.setCharFormat(format);
    cursor.insertText("[" + typeStr + "]");

    // Insert message content
    format.setForeground(QColor("#FFFFFF"));
    cursor.setCharFormat(format);
    cursor.insertText(" - " + message + "\n");

    // Auto-scroll
    m_logWidget->verticalScrollBar()->setValue(m_logWidget->verticalScrollBar()->maximum());
}





























/**************************************************************************
 * File Name    :   dp_actionlogger.h
 * Author       :   Manoj Loganathan
 * Created Date :   19 Nov, 2025
 * Description  :   This file contains Singleton class managing real-time
                    action logging class declaration
**************************************************************************/

/**************************************************************************
 * Company Name :   Data Patterns (India) Limited
 * Address      :   Plot # H9, Fourth Main Road, SIPCOT IT Park, Siruseri,
                    Off Rajiv Gandhi Salai (OMR), Pudupakkam P.O.,
                    Chennai-603103 | India
 * Email        :   support@datapatterns.co.in
 * Website      :   http://www.datapatternsindia.com
 * Phone        :   +91-44-4741-4000
 * FAX          :   +91-44-4741-4444
 * Copyright    :   Copyright © 2025 Data Patterns (India) Limited
                    All Rights Reserved.
**************************************************************************/

#ifndef ACTIONLOGGER_H
#define ACTIONLOGGER_H

#include <QObject>
#include <QTextEdit>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QMutex>
#include <QFont>

class ActionLogger : public QObject
{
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
    void initialize(QTextEdit* logWidget, QFont &font);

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
