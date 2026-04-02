//
// Created by hsyubuntu on 3/3/26.
//

#ifndef UNTITLED_IMGDOWNLOARDER_H
#define UNTITLED_IMGDOWNLOARDER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QFile>
#include <QDir>
#include <QPointer>
#include <QSslSocket>
#include <QSet>
#include <QDebug>
#include <QFileInfo>

class ImageManager : public QObject {
    Q_OBJECT
public:
    static ImageManager& instance() {
        static ImageManager _instance;
        return _instance;
    }

    void loadImage(const QString &url, const QString &savePath, QObject* receiver, const char* slot);
    void downloadImage(const QString &url, const QString &savePath);

    signals:
        void imageFinished(const QString &savePath, bool success);

private:
    explicit ImageManager(QObject *parent = nullptr);
    QNetworkAccessManager *m_netManager;
    QSet<QString> m_activeDownloads; // 防止重复下载同一 URL
};

#endif //UNTITLED_IMGDOWNLOARDER_H