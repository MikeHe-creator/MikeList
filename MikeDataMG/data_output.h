//
// Created by hsyubuntu on 3/17/26.
//

#ifndef UNTITLED_DATA_OUTPUT_H
#define UNTITLED_DATA_OUTPUT_H

#include <QWidget>
#include <QDir>
#include <QStandardPaths>
#include <QSettings>
#include <QCoreApplication>
#include <QProcess>
#include <QMessageBox>

class data_output : public QWidget {
    Q_OBJECT
public:
    explicit data_output(const QString &dirPath, QWidget *parent = nullptr);

private:
    QProcess *processPtr;
};


#endif //UNTITLED_DATA_OUTPUT_H