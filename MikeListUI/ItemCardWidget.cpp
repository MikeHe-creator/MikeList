//
// Created by hsyubuntu on 3/2/26.
//

#include "ItemCardWidget.h"
#include "imgDownloarder.h"
#include "newItemAdd.h"

ItemCardWidget::ItemCardWidget(const QJsonObject &data, QWidget *parent) : QWidget(parent) {
    this->setFixedSize(350, 150);
    this->setStyleSheet("ItemCardWidget { background-color: #f5f5f5; border-radius: 8px; }");
    this->m_itemData = data;
    mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(15);

    itemCoverLabel = new QLabel(this);
    itemCoverLabel->setFixedSize(100, 130);
    itemCoverLabel->setStyleSheet("border-radius: 5px; background-color: #ddd;");
    itemCoverLabel->setScaledContents(true);

    QString imgUrlStr = data.value("illustration").toString();
    QString itemName = data.value("name").toString();

    if (imgUrlStr.startsWith("http")) {
        QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
        QDir tempImgDir(cacheDir + "/tempImg");
        QString safeFileName = itemName.replace("/", "_").replace("\\", "_") + ".jpg";
        QString localFilePath = tempImgDir.filePath(safeFileName);
        itemCoverLabel->setPixmap(QPixmap(":/APP_resources/animeList_default.jpeg").scaled(100, 130,
            Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        ImageManager::instance().loadImage(imgUrlStr, localFilePath, this, "onImageLoaded");
    } else {
        // 本地路径逻辑
        QString path = imgUrlStr.isEmpty() ? ":/APP_resources/animeList_default.jpeg" : imgUrlStr;
        itemCoverLabel->setPixmap(QPixmap(path).scaled(100, 130, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    }

    // --- 右侧：内容区 ---
    itemRightLayout = new QVBoxLayout();
    itemRightLayout->setSpacing(0);
    itemRightLayout->setAlignment(Qt::AlignTop);
    itemRightLayout->setContentsMargins(0, 0, 0, 0);

    itemTitleLabel = new QLabel(itemName, this);
    itemTitleLabel->setStyleSheet("font-weight: bold; font-size: 16px; color: #333; padding: 0px; margin: 0px;");
    itemTitleLabel->setWordWrap(true);
    itemRightLayout->addWidget(itemTitleLabel);
    itemRightLayout->addSpacing(4);

    tagLayout = new QHBoxLayout();
    tagLayout->setSpacing(5);
    tagLayout->setContentsMargins(0, 0, 0, 0);
    tagLayout->setAlignment(Qt::AlignLeft);

    QString fullTags = data.value("tag").toString();
    QStringList tagList = fullTags.split(",", Qt::SkipEmptyParts);
    for (const QString& tagText : tagList) {
        tagLabel = new QLabel(tagText.trimmed(), this);
        tagLabel->setStyleSheet("background-color: #FFD700; color: white; padding: 2px 6px; "
                                "border-radius: 3px; font-size: 11px; font-weight: bold;");
        tagLayout->addWidget(tagLabel);
    }
    itemRightLayout->addLayout(tagLayout);
    itemRightLayout->addStretch();

    itemBtnLayout = new QHBoxLayout();
    itemBtnLayout->setSpacing(10);
    itemBtnLayout->setContentsMargins(0, 0, 0, 0);
    itemEditBtn = new QPushButton("修改", this);
    itemDelBtn = new QPushButton("删除", this);
    itemJumpBtn = new QPushButton("跳转", this);

    QString btnStyle = "QPushButton { color: white; border-radius: 4px; padding: 5px; font-size: 13px; min-width: 60px; }";
    itemEditBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #BC00ED; }");
    itemDelBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #74A2FF; }");
    itemJumpBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #FF5500; }");
    this->m_itemData = data;
    connect(itemEditBtn, &QPushButton::clicked, this, [this]() {
        QJsonObject opData = m_itemData;
        opData.insert("action", "modify");
        emit this->requestEdit(opData);
    });
    connect(itemDelBtn, &QPushButton::clicked, this, [this]() {
        QString itemName = m_itemData.value("name").toString("未知条目");
        QString info = QString("确定要删除 “%1” 吗？").arg(itemName);
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this->window(), "确认删除", info, QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No) return;
        QJsonObject opData = m_itemData;
        opData.insert("action", "delete");
        emit this->requestEdit(opData);
    });
    connect(itemJumpBtn, &QPushButton::clicked, this, [this]() {
        QString sourceUrl = m_itemData.value("source").toString().trimmed();
        if (sourceUrl.isEmpty() || sourceUrl == "null") {
            QMessageBox::warning(this->window(), "跳转失败", "链接为空，无法跳转！");
            return;
        }
        if (!sourceUrl.startsWith("http://") && !sourceUrl.startsWith("https://") && !sourceUrl.contains(":/")) {
            sourceUrl = "http://" + sourceUrl;
        }
        bool ok = QDesktopServices::openUrl(QUrl(sourceUrl));
        if (!ok) {
            QMessageBox::warning(this->window(), "跳转失败", "无法打开该链接，请核对链接格式是否正确。");
        }
    });

    itemBtnLayout->addWidget(itemEditBtn);
    itemBtnLayout->addWidget(itemDelBtn);
    itemBtnLayout->addWidget(itemJumpBtn);
    itemRightLayout->addLayout(itemBtnLayout);

    mainLayout->addWidget(itemCoverLabel);
    mainLayout->addLayout(itemRightLayout);
    connect(itemEditBtn, &QPushButton::clicked, this, &ItemCardWidget::editClicked);
}

void ItemCardWidget::onImageLoaded(const QString &path, bool success) {
    if (success) {
        QPixmap pix(path);
        if (!pix.isNull()) {
            itemCoverLabel->setPixmap(pix.scaled(100, 130,Qt::KeepAspectRatioByExpanding,Qt::SmoothTransformation));
        }
    }
}