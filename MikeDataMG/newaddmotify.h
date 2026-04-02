//
// Created by hsyubuntu on 3/6/26.
//

#ifndef UNTITLED_NEWADDMOTIFY_H
#define UNTITLED_NEWADDMOTIFY_H

#include <QObject>
#include <QJsonObject>
#include <QSettings>
#include <QCoreApplication>
#include <QProcess>
#include <QJsonDocument>
#include <QTimer>
#include <QStandardPaths>
#include <QDir>
#include <QJsonArray>

class newaddmotify: public QObject {
    Q_OBJECT
public:
    explicit newaddmotify(const QJsonObject &data, QObject *parent = nullptr);

    static bool isNameValid(const QString &name);
    static bool isTagValid(const QString &tag);
    static bool isUrlValid(const QString &url);
    signals:
    void finishedSuccess();
private:
    QProcess *processPtr;
};


#endif //UNTITLED_NEWADDMOTIFY_H