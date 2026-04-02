//
// Created by hsyubuntu on 3/19/26.
//

#ifndef UNTITLED_INSTALLERUI_H
#define UNTITLED_INSTALLERUI_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QGraphicsDropShadowEffect>
#include <QLineEdit>
#include <QPushButton>
#include <QFileDialog>
#include <QStackedWidget>
#include <QProgressBar>
#include <QThread>
#include "InstallWorker.h"



class InstallerUI : public QWidget {
    Q_OBJECT
public:
    explicit InstallerUI(QWidget *parent = nullptr);
private:
    QWidget *installHeader, *pagePath, *pageProgress, *bottomWidget;
    QLabel *textLabel, *tipLabel, *progressLabel;
    QVBoxLayout *installHeaderLayout, *mainLayout, *pagePathLayout, *pageProgressLayout;
    QGraphicsDropShadowEffect *fontShadow;
    QHBoxLayout *pathLayout;
    QLineEdit *pathLineEdit;
    QPushButton *browseButton, *nextButton;
    QHBoxLayout *bottomLayout;
    QProgressBar *progressBar;
    QStackedWidget *stackedWidget;
    QThread* thread;
    InstallWorker *worker;
};


#endif //UNTITLED_INSTALLERUI_H