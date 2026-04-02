//
// Created by hsyubuntu on 2/23/26.
//

#include "MikeListData.h"

MikeListData::MikeListData(const QString &filePath) {
    QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QDir dir(cacheDir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            qWarning() << "Failed to create directory:" << cacheDir;
            return;
        }
    }
    QString jsonPath = dir.filePath("path_config.json");
    QJsonObject jsonObj;
    jsonObj["last_imported_path"] = filePath;
    jsonObj["import_time"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    QJsonDocument doc(jsonObj);
    QFile file(jsonPath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
        qDebug() << "已将路径存入缓存 JSON:" << jsonPath;
    } else {
        qWarning() << "无法打开缓存文件进行写入:" << file.errorString();
    }
    if (file.exists()) {
        getdatasFromExcel(filePath,jsonPath);
    }
}

void MikeListData::getdatasFromExcel(const QString &filePath, const QString &jsonPath) {
    QString appDir = QCoreApplication::applicationDirPath();
    QString pythonIni= appDir + "/pypath.ini";
    QSettings settings(pythonIni, QSettings::IniFormat);
    QString pyproject = settings.value("Paths/python_dir", "default_path_if_failed").toString();
    #ifdef Q_OS_WIN
    QString pythonExe = pyproject + "/.venv/Scripts/python.exe";
    #else
    QString pythonExe = pyproject + "/python_dist/.venv/bin/python3";
    #endif
    QString scriptPath = pyproject + "/getdata.py";

    // qDebug() << "--- Python 调用调试信息 ---";
    // qDebug() << "INI 路径:" << pythonIni;
    // qDebug() << "从 INI 读取的 pyproject:" << pyproject;
    // qDebug() << "最终 PythonExe:" << pythonExe;
    // qDebug() << "最终 scriptPath:" << scriptPath;
    // qDebug() << "PythonExe 是否存在:" << QFile::exists(pythonExe);
    // qDebug() << "脚本是否存在:" << QFile::exists(scriptPath);

    auto *processPtr = new QProcess(nullptr);
    QStringList arguments;
    arguments << "-u" << scriptPath << filePath << jsonPath;
    processPtr->start(pythonExe, arguments);
    if (!processPtr->waitForStarted()) {
        qWarning() << "启动失败";
        delete processPtr;
        return;
    }

    connect(processPtr, &QProcess::finished, [this, processPtr](int exitCode) {
        if (exitCode == 0) {
            QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
            QDir dir(cacheDir);
            QStringList targetFiles = {"动漫清单.json", "影视清单.json"};
            for (const QString &fileName : targetFiles) {
                QString fullPath = dir.filePath(fileName);
                if (QFile::exists(fullPath)) {
                    QJsonArray processedData = parseJsonData(fullPath);
                    QFile outFile(fullPath);
                    if (outFile.open(QIODevice::WriteOnly)) {
                        QJsonDocument outDoc(processedData);
                        outFile.write(outDoc.toJson());
                        outFile.close();
                        qDebug() << "已持久化加工后的数据至:" << fileName;
                    }
                }
            }
            emit dataImportFinished(true);
        } else {
            QByteArray error = processPtr->readAllStandardError();
            qWarning() << "❌ Python 运行出错! 错误代码:" << exitCode;
            qWarning() << "错误详情:" << QString::fromUtf8(error);
        }
        processPtr->deleteLater();
    });
    QTimer::singleShot(30000, [processPtr]() {
        if (processPtr) {
            if (processPtr->state() != QProcess::NotRunning) {
                qWarning() << "超时强制退出";
                processPtr->kill();
                processPtr->deleteLater();
            }
        }
    });
}

QJsonArray MikeListData::parseJsonData(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) return {};
    QByteArray jsonData = file.readAll();
    file.close();

    if (jsonData.startsWith("\xEF\xBB\xBF")) jsonData = jsonData.mid(3);
    jsonData.replace(": NaN", ": null");
    QJsonDocument doc = QJsonDocument::fromJson(jsonData);
    if (doc.isNull()) return {};

    QJsonArray sourceArray = doc.array();
    QJsonArray processedArray;
    QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QString tempDirPath = QDir(cacheDir).filePath("tempImg");

    static QRegularExpression urlRe(R"((https?://[^\s"'\)]+))");
    static QRegularExpression fileRe(R"([\\/:*?"<>|])");
    for (auto && i : sourceArray) {
        QJsonObject obj = i.toObject();
        QString itemName = obj.value("name").toString();
        QString safeFileName = itemName;
        safeFileName.replace(fileRe, "_");
        obj.insert("local_cache_path", tempDirPath + "/" + safeFileName + ".jpg");
        QString rawSource = obj.value("source").toString();
        QRegularExpressionMatch sourceMatch = urlRe.match(rawSource);
        if (sourceMatch.hasMatch()) {
            obj.insert("source", sourceMatch.captured(1));
        } else if (rawSource == "无") {
            obj.insert("source", "");
        }
        QString rawImg = obj.value("illustration").toString();
        QRegularExpressionMatch imgMatch = urlRe.match(rawImg);
        if (imgMatch.hasMatch()) {
            obj.insert("illustration", imgMatch.captured(1));
        }
        processedArray.append(obj);
    }
    return processedArray;
}