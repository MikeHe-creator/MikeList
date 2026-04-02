//
// Created by hsyubuntu on 3/23/26.
//

#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDateTime>
#include <QTextStream>

void customMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg) {
    QString timeStr = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    QString typeStr;
    switch (type) {
        case QtDebugMsg:    typeStr = "Debug";    break;
        case QtWarningMsg:  typeStr = "Warning";  break;
        case QtCriticalMsg: typeStr = "Critical"; break;
        case QtFatalMsg:    typeStr = "Fatal";    break;
        case QtInfoMsg:     typeStr = "Info";     break;
    }

    // --- 1. 控制台实时输出 ---
    QByteArray localMsg = msg.toLocal8Bit();
    fprintf(stderr, "[%s] %s: %s\n",
            timeStr.toUtf8().constData(),
            typeStr.toUtf8().constData(),
            localMsg.constData());
    fflush(stderr);

    // --- 2. 写入格式化的 JSON 日志 ---
    QString cachePath = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QDir dir(cachePath);
    if (!dir.exists()) dir.mkpath(".");
    QString filePath = dir.absoluteFilePath("crash_log.json");

    QJsonObject logEntry;
    logEntry["printTime"] = timeStr;
    logEntry["level"] = typeStr;
    logEntry["printLog"] = msg; // 按照你的要求改为 printLog
    logEntry["location"] = QString("%1:%2").arg(context.file).arg(context.line);

    QFile file(filePath);
    // 使用 Append 模式，并在每个对象之间添加分割线或换行
    if (file.open(QIODevice::WriteOnly | QIODevice::Append)) {
        QJsonDocument doc(logEntry);
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
    }
}