//
// Created by hsyubuntu on 2/23/26.
//

#ifndef UNTITLED_MIKELISTDATA_H
#define UNTITLED_MIKELISTDATA_H

#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QProcess>
#include <QCoreApplication>
#include <QObject>
#include <QTimer>
#include <QSettings>
#include <QJsonArray>

class MikeListData : public QObject {
    Q_OBJECT
    public:
       explicit MikeListData(const QString &filePath);
       void getdatasFromExcel(const QString &filePath,const QString &jsonPath);
       static QJsonArray parseJsonData(const QString &filePath);

    signals:
       void dataImportFinished(bool success);
};


#endif //UNTITLED_MIKELISTDATA_H