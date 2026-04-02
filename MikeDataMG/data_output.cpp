//
// Created by hsyubuntu on 3/17/26.
//

#include "data_output.h"

data_output::data_output(const QString &dirPath, QWidget *parent) : QWidget(parent) {
    QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QString dongmanJson = cacheDir + "/动漫清单.json";
    QString yingshiJson = cacheDir + "/影视清单.json";
    if (!QFile::exists(dongmanJson) || !QFile::exists(yingshiJson)) {
        QMessageBox::warning(this, "数据缺失",
            "未能在缓存目录中找到动漫或影视清单文件，无法导出。\n"
            "路径：" + cacheDir);
        this->deleteLater();
        return;
    }
    QString appDir = QCoreApplication::applicationDirPath();
    QSettings settings(appDir + "/pypath.ini", QSettings::IniFormat);
    QString pyproject = settings.value("Paths/python_dir").toString();
    #ifdef Q_OS_WIN
    QString pythonExe = QDir::toNativeSeparators(pyproject + "/.venv/Scripts/python.exe");
    #else
    QString pythonExe = pyproject + "/python_dist/.venv/bin/python3";
    #endif
    QString scriptPath = QDir::toNativeSeparators(pyproject + "/out_data.py");
    processPtr = new QProcess(this);
    processPtr->setProcessChannelMode(QProcess::MergedChannels);
    connect(processPtr, &QProcess::readyReadStandardOutput, this, [this](){
        QByteArray rawData = processPtr->readAllStandardOutput().trimmed();
        qDebug() << "Python Output:" << QString::fromUtf8(rawData);
    });
    connect(processPtr, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, [this](int exitCode, QProcess::ExitStatus exitStatus){
        if (exitStatus == QProcess::NormalExit && exitCode == 0) {
            QMessageBox::information(this, "导出成功", "数据已成功导出！");
        } else {
            QMessageBox::critical(this, "导出失败", "导出过程中出现错误，错误代码：" + QString::number(exitCode));
        }
        this->deleteLater();
    });
    connect(processPtr, &QProcess::finished, this, [this](int exitCode){
        qDebug() << "Process finished with code:" << exitCode;
        this->deleteLater();
    });
    QStringList arguments;
    arguments << "-u" << scriptPath << cacheDir << dirPath;
    qDebug() << "Try starting:" << pythonExe;
    processPtr->start(pythonExe, arguments);
    if (!processPtr->waitForStarted()) {
        qWarning() << "启动失败:" << processPtr->errorString();
        this->deleteLater();
    }
}