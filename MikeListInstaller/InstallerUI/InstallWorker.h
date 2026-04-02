//
// Created by Mike on 2026/3/31.
//

#ifndef UNTITLED_INSTALLWORKER_H
#define UNTITLED_INSTALLWORKER_H

#include <QObject>
#include <QString>

class InstallWorker : public QObject {
    Q_OBJECT
public:
    explicit InstallWorker(QString targetPath);

public slots:
    void process(); // 声明，不写大括号逻辑

    signals:
        void progressUpdate(int value, QString status);
    void finished();

private:
    QString m_targetPath;
    void createShortcut(); // 声明
};

#endif