//
// Created by hsyubuntu on 3/19/26.
//

#include "InstallerUI.h"
#include "InstallWorker.h"

InstallerUI::InstallerUI(QWidget *parent) : QWidget(parent) {
    this->setFixedSize(700, 400);

    // 全局主布局
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // --- 上半部分：Header (50%) ---
    installHeader = new QWidget(this);
    installHeader->setObjectName("installHeader");
    installHeader->setStyleSheet(
        "QWidget#installHeader {"
        "   background-image: url(:/APP_resources/animeList_default.jpeg);"
        "   background-repeat: no-repeat;"
        "   background-position: center;"
        "   background-color: #2c3e50;"
        "}"
    );
    installHeaderLayout = new QVBoxLayout(installHeader);

    textLabel = new QLabel("欢迎使用Mike清单", installHeader);
    textLabel->setStyleSheet("background: transparent; color: white;");

    QFont Watching_font;
    Watching_font.setPointSize(28);
    Watching_font.setBold(true);
    textLabel->setFont(Watching_font);

    fontShadow = new QGraphicsDropShadowEffect(this);
    fontShadow->setBlurRadius(15);
    fontShadow->setColor(QColor(0, 0, 0, 180));
    fontShadow->setOffset(0, 2);
    textLabel->setGraphicsEffect(fontShadow);

    installHeaderLayout->addWidget(textLabel, 0, Qt::AlignCenter);
    mainLayout->addWidget(installHeader, 1);

    // --- 下半部分：堆栈窗口容器 (50%) ---
    stackedWidget = new QStackedWidget(this);

    // =================== 页面 1: 路径选择 ===================
    pagePath = new QWidget();
    pagePathLayout = new QVBoxLayout(pagePath);
    pagePathLayout->setContentsMargins(60, 20, 60, 0);
    pagePathLayout->setSpacing(15);
    pagePathLayout->addStretch(1);

    tipLabel = new QLabel("请选择安装目录：", pagePath);
    tipLabel->setStyleSheet("font-size: 14px; color: #333; font-weight: bold;");
    pagePathLayout->addWidget(tipLabel);

    pathLayout = new QHBoxLayout();
    pathLayout->setSpacing(10);
    pathLineEdit = new QLineEdit(pagePath);
    pathLineEdit->setText(QDir::toNativeSeparators("C:/Program Files (x86)/MikeList"));
    pathLineEdit->setStyleSheet(
        "QLineEdit { padding: 8px; border: 1px solid #ccc; border-radius: 4px; background: white; font-size: 12px; }"
    );

    browseButton = new QPushButton("浏览", pagePath);
    browseButton->setCursor(Qt::PointingHandCursor);
    browseButton->setFixedWidth(75);
    browseButton->setFixedHeight(32);
    browseButton->setStyleSheet(
        "QPushButton { padding: 8px; background-color: #f0f0f0; border: 1px solid #bbb; border-radius: 4px; }"
        "QPushButton:hover { background-color: #e5e5e5; }"
    );

    pathLayout->addWidget(pathLineEdit);
    pathLayout->addWidget(browseButton);
    pagePathLayout->addLayout(pathLayout);
    pagePathLayout->addStretch(1);

    // =================== 页面 2: 进度展示 ===================
    pageProgress = new QWidget();
    pageProgressLayout = new QVBoxLayout(pageProgress);
    pageProgressLayout->setContentsMargins(60, 20, 60, 0);
    pageProgressLayout->addStretch(1);

    progressLabel = new QLabel("正在安装，请稍候...", pageProgress);
    progressLabel->setStyleSheet("font-size: 14px; color: #333; font-weight: bold;");

    progressBar = new QProgressBar(pageProgress);
    progressBar->setRange(0, 100);
    progressBar->setValue(0);
    progressBar->setFixedHeight(25);
    progressBar->setStyleSheet(
        "QProgressBar { border: 1px solid #bbb; border-radius: 4px; background-color: #eee; text-align: center; color: black; }"
        "QProgressBar::chunk { background-color: #16ADEF; border-radius: 2px; }"
    );

    pageProgressLayout->addWidget(progressLabel);
    pageProgressLayout->addWidget(progressBar);
    pageProgressLayout->addStretch(1);

    // 将页面添加到堆栈
    stackedWidget->addWidget(pagePath);     // Index 0
    stackedWidget->addWidget(pageProgress); // Index 1
    mainLayout->addWidget(stackedWidget, 1);

    // --- 底部按钮区域 (固定在最下方) ---
    bottomWidget = new QWidget(this);
    bottomWidget->setFixedHeight(60);
    bottomLayout = new QHBoxLayout(bottomWidget);
    bottomLayout->setContentsMargins(0, 0, 60, 0);

    nextButton = new QPushButton("下一步", bottomWidget);
    nextButton->setCursor(Qt::PointingHandCursor);
    nextButton->setFixedWidth(100);
    nextButton->setFixedHeight(35);
    nextButton->setStyleSheet(
        "QPushButton { background-color: #16ADEF; color: white; border: none; border-radius: 4px; font-weight: bold; }"
        "QPushButton:hover { background-color: #4184F0; }"
        "QPushButton:disabled { background-color: #ccc; }"
    );

    bottomLayout->addStretch(1);
    bottomLayout->addWidget(nextButton);
    mainLayout->addWidget(bottomWidget);

    // --- 信号与槽连接 ---

    // 浏览文件夹逻辑
    connect(browseButton, &QPushButton::clicked, this, [this]() {
        QString dir = QFileDialog::getExistingDirectory(this, "选择安装目录",
            pathLineEdit->text(),
            QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
        if (!dir.isEmpty()) {
            pathLineEdit->setText(QDir::toNativeSeparators(dir));
        }
    });

    // “下一步”按钮点击切换逻辑
    connect(nextButton, &QPushButton::clicked, this, [this]() {
        if (stackedWidget->currentIndex() == 0) {
            QString targetDir = pathLineEdit->text();
            QDir().mkpath(targetDir);

            stackedWidget->setCurrentIndex(1);
            nextButton->setEnabled(false);
            nextButton->setText("安装中...");

            thread = new QThread;
            worker = new InstallWorker(targetDir);
            worker->moveToThread(thread);

            connect(worker, &InstallWorker::progressUpdate, this, [this](int val, const QString& status) {
                progressBar->setValue(val);
                progressLabel->setText(status);
            });

        connect(worker, &InstallWorker::finished, this, [this]() {
            nextButton->setEnabled(true);
            nextButton->setText("完成");
            progressLabel->setText("安装已成功完成！");
            thread->quit();
            worker->deleteLater();
            thread->deleteLater();
        });

            connect(thread, &QThread::started, worker, &InstallWorker::process);
            thread->start();
        } else {
            this->close();
        }
    });
}
