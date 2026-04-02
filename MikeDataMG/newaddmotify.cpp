//
// Created by hsyubuntu on 3/6/26.
//

#include "newaddmotify.h"
#include <qguiapplication_platform.h>
#include "../MikeListUI/MikeListUI.h"

newaddmotify::newaddmotify(const QJsonObject &data, QObject *parent) : QObject(parent) {
    QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QDir dir(cacheDir);
    QString jsonPath = dir.filePath("path_config.json");
    QFile file(jsonPath);
    QString excelFilePath;

    if (file.open(QIODevice::ReadOnly)) {
        QByteArray jsonData = file.readAll();
        file.close();
        QJsonDocument doc = QJsonDocument::fromJson(jsonData);
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject jsonObj = doc.object();
            if (jsonObj.contains("history") && jsonObj["history"].isArray()) {
                QJsonArray historyArray = jsonObj["history"].toArray();
                if (!historyArray.isEmpty()) {
                    QJsonObject firstItem = historyArray.at(0).toObject();
                    excelFilePath = firstItem.value("path").toString();
                    qDebug() << "✅ 成功从历史记录读取路径:" << excelFilePath;
                }
            }
        }
    }
    //windows上完善的：
    if (excelFilePath.isEmpty()) {
        excelFilePath = dir.absoluteFilePath("default_records.xlsx");
        qDebug() << "首次运行或配置丢失，自动创建默认路径:" << excelFilePath;
        MikeListUI::saveLastImportPath(excelFilePath);
    }
    QJsonObject mergedData = data;
    mergedData["excel_file_path"] = excelFilePath;

    QString appDir = QCoreApplication::applicationDirPath();
    QString pythonIni = appDir + "/pypath.ini";
    QSettings settings(pythonIni, QSettings::IniFormat);
    QString pyproject = settings.value("Paths/python_dir", "default").toString();
    #ifdef Q_OS_WIN
    QString pythonExe = pyproject + R"(/python_dist/python.exe)";
    #else
    QString pythonExe = pyproject + "/python_dist/.venv/bin/python3";
    #endif
    QString scriptPath = pyproject + "/createModify.py";

    qDebug() << "--- Python 调用调试信息 ---";
    qDebug() << "INI 路径:" << pythonIni;
    qDebug() << "从 INI 读取的 pyproject:" << pyproject;
    qDebug() << "最终 PythonExe:" << pythonExe;
    qDebug() << "最终 scriptPath:" << scriptPath;
    qDebug() << "PythonExe 是否存在:" << QFile::exists(pythonExe);
    qDebug() << "脚本是否存在:" << QFile::exists(scriptPath);

    processPtr = new QProcess(nullptr);
    QStringList arguments;
    QJsonDocument doc(mergedData);
    QString jsonString = doc.toJson(QJsonDocument::Compact);
    arguments << "-u" << scriptPath << jsonString;

    connect(processPtr, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),this, [this](int exitCode){
        qDebug() << "Python 脚本已退出，退出码:" << exitCode;
        if (exitCode == 0) {emit finishedSuccess(); }
        processPtr->deleteLater();
        this->deleteLater();
    });
    connect(processPtr, &QProcess::readyReadStandardOutput, [this](){
        QByteArray rawData = processPtr->readAllStandardOutput();
        QString outputText = QString::fromUtf8(rawData).trimmed();
        qDebug() << "Python 输出:" << outputText;
    });
    connect(processPtr, &QProcess::readyReadStandardError, [this](){
        QByteArray errorData = processPtr->readAllStandardError();
        QString errorText = QString::fromUtf8(errorData).trimmed();
        qWarning() << "⚠️ Python 脚本报错：\n" << errorText;
    });
    processPtr->start(pythonExe, arguments);
    if (!processPtr->waitForStarted()) {
        qWarning() << "启动失败";
        this->deleteLater();
    }
}

bool newaddmotify::isNameValid(const QString &name) {
    return !name.trimmed().isEmpty();
}

bool newaddmotify::isTagValid(const QString &tag) {
    return !tag.trimmed().isEmpty();
}

bool newaddmotify::isUrlValid(const QString &url) {
    if (url.isEmpty()) return true;
    static QRegularExpression urlRegExp(R"(^https?://.+$)");
    return urlRegExp.match(url).hasMatch();
}