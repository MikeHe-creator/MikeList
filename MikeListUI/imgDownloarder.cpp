//
// Created by hsyubuntu on 3/3/26.
//

#include "imgDownloarder.h"

ImageManager::ImageManager(QObject *parent) : QObject(parent) {
    m_netManager = new QNetworkAccessManager(this);
    if (!QSslSocket::supportsSsl()) {
        qWarning() << "警告: 当前平台未检测到 SSL 后端，HTTPS 下载将失败！";
        qWarning() << "期望的库版本:" << QSslSocket::sslLibraryBuildVersionString();
    }
}

void ImageManager::loadImage(const QString &url, const QString &savePath, QObject* receiver, const char* slot) {
    if (!receiver) return;
    if (QFile::exists(savePath)) {
        QMetaObject::invokeMethod(receiver, [receiver, slot, savePath]() {
            QMetaObject::invokeMethod(receiver, slot, Q_ARG(QString, savePath), Q_ARG(bool, true));
        }, Qt::QueuedConnection);
        return;
    }
    if (m_activeDownloads.contains(url)) return;
    m_activeDownloads.insert(url);
    QUrl qurl(url);
    QNetworkRequest request(qurl);
    request.setHeader(QNetworkRequest::UserAgentHeader, "MikeListManager/1.0");
    QNetworkReply* reply = m_netManager->get(request);
    QPointer<QObject> safeReceiver = receiver;

    connect(reply, &QNetworkReply::finished, this, [this, reply, url, savePath, safeReceiver, slot]() {
        reply->deleteLater();
        m_activeDownloads.remove(url);

        bool success = false;
        if (reply->error() == QNetworkReply::NoError) {
            QFileInfo fileInfo(savePath);
            QDir().mkpath(fileInfo.absolutePath());

            QFile file(savePath);
            if (file.open(QIODevice::WriteOnly)) {
                file.write(reply->readAll());
                file.close();
                success = true;
            }
        } else {
            qDebug() << "下载失败:" << reply->errorString() << " URL:" << url;
        }

        if (safeReceiver) {
            QMetaObject::invokeMethod(safeReceiver.data(), slot,Qt::AutoConnection,Q_ARG(QString, savePath),Q_ARG(bool, success));
        }
        emit imageFinished(savePath, success);
    });

    connect(reply, &QNetworkReply::sslErrors, reply, [reply](const QList<QSslError> &errors) {
        for (const auto &err : errors) qDebug() << "SSL Error:" << err.errorString();
        // 如果你确信来源安全，可以开启下面这行
        // reply->ignoreSslErrors();
    });
}