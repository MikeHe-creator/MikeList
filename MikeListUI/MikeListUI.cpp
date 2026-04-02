//
// Created by hsyubuntu on 2/21/26.
//

#include "MikeListUI.h"
#include "ItemCardWidget.h"
#include "imgDownloarder.h"
#include "../MikeDataMG/MikeListData.h"
#include "newItemAdd.h"
#include "../MikeDataMG/newaddmotify.h"
#include "../MikeDataMG/data_output.h"

MikeListUI::MikeListUI(QWidget *parent) : QWidget(parent) {
    container = new QWidget(this);
    containerLayout = new QVBoxLayout(container);

    textLabel = new QLabel("欢迎使用Mike清单", container);
    textLabel->setAlignment(Qt::AlignLeft);
    textLabel->setStyleSheet("background: transparent;");
    QFont Watching_font;
    Watching_font.setPointSize(28);
    Watching_font.setBold(true);
    textLabel->setFont(Watching_font);

    searchBar = new QLineEdit(container);
    searchBar->setPlaceholderText("搜索...");
    searchBar->setClearButtonEnabled(true);
    searchBar->setStyleSheet("background-color: white;");
    searchBar->setFixedWidth(200);
    searchBar->setStyleSheet("border-radius: 10px; padding: 5px; background: transparent;background-color: white;");

    Excel_btn= new QPushButton(container);
    Excel_btn->setIcon(QIcon(":/APP_resources/icons/excel.png"));
    Excel_btn->setIconSize(QSize(30, 30));
    Excel_btn->setStyleSheet("border-radius: 10px; background:white");
    Settings_btn = new QToolButton(container);
    Settings_btn->setIcon(QIcon(":/APP_resources/icons/cogwheel.png"));
    Settings_btn->setIconSize(QSize(23, 23));
    Settings_btn->setPopupMode(QToolButton::InstantPopup);
    Settings_btn->setStyleSheet("QToolButton {border: none;border-radius: 10px;background-color: white;padding: 2px;}"
        "QToolButton::menu-indicator {image: none;}");
    settingsMenu = new QMenu(Settings_btn);
    settingsClear1 = new QMenu("缓存清理", settingsMenu);
    data_manage = new QMenu("数据管理", settingsMenu);
    QAction *action1_1 = settingsClear1->addAction("清空无效缓存");
    QAction *action1_2 = settingsClear1->addAction("清空全部数据");
    QAction *action2_1 = data_manage->addAction("数据导入");
    QAction *action2_2 = data_manage->addAction("数据新增");
    QAction *action2_3 = data_manage->addAction("数据导出");
    settingsMenu->addMenu(settingsClear1);
    settingsMenu->addMenu(data_manage);
    Settings_btn->setMenu(settingsMenu);

    bodyLayout = new QHBoxLayout();
    imageLabel = new QLabel(container);
    QPixmap pixmap(":APP_resources/animeList_default.jpeg");
    QPixmap scaledPixmap = pixmap.scaled(QSize(150, 180),Qt::KeepAspectRatio,Qt::SmoothTransformation);
    imageLabel->setPixmap(scaledPixmap);
    imageLabel->setScaledContents(false);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setFixedSize(150, 180);
    imageLabel->setStyleSheet("border: 1px solid transparent; border-radius: 10px;");

    tagsFu = new QWidget(container);
    tagLabel = new QLabel(tagsFu);
    itemEditBtn = new QPushButton("修改", this);
    itemDelBtn = new QPushButton("删除", this);
    itemJumpBtn = new QPushButton("跳转", this);
    QString btnStyle = "QPushButton { color: white; border-radius: 4px; padding: 5px; font-size: 13px; min-width: 60px; }";
    itemEditBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #BC00ED; }");
    itemDelBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #74A2FF; }");
    itemJumpBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #FF5500; }");
    itemBtnLayout = new QHBoxLayout();
    itemBtnLayout->setSpacing(10);
    itemBtnLayout->setContentsMargins(0, 0, 0, 0);
    itemBtnLayout->addWidget(itemEditBtn);
    itemBtnLayout->addWidget(itemDelBtn);
    itemBtnLayout->addWidget(itemJumpBtn);

    // B. 组装右侧垂直区 (标签 + 弹簧 + 按钮行)
    rightContentLayout = new QVBoxLayout();
    rightContentLayout->setContentsMargins(0, 0, 0, 0);
    rightContentLayout->setSpacing(5);
    rightContentLayout->addWidget(tagsFu);
    rightContentLayout->addStretch();
    rightContentLayout->addLayout(itemBtnLayout); // 现在 itemBtnLayout 已经有效了

    // C. 组装主体水平区 (图片 + 右侧区)
    bodyLayout = new QHBoxLayout();
    bodyLayout->setSpacing(15);
    bodyLayout->addWidget(imageLabel);
    bodyLayout->addLayout(rightContentLayout);
    bodyLayout->addStretch();

    // D. 组装顶部工具栏
    hLayout = new QHBoxLayout();
    hLayout->addStretch();
    hLayout->addWidget(searchBar);
    hLayout->addWidget(Excel_btn);
    hLayout->addWidget(Settings_btn);

    // E. 最后放入主布局
    containerLayout->addLayout(hLayout);
    containerLayout->addWidget(textLabel);
    containerLayout->addLayout(bodyLayout);
    containerLayout->setContentsMargins(10, 10, 10, 10);

    caozuo = new QWidget(this);
    guankan=new QComboBox(caozuo);
    leibie=new QComboBox(caozuo);
    yearTime=new QComboBox(caozuo);
    guankan->addItems({"未观看","已观看","全部"});
    leibie->addItems({"二次元","影视剧"});
    yearTime->addItems({"全部"});
    caozuoLayout = new QHBoxLayout(caozuo);
    caozuoLayout->addStretch();
    caozuoLayout->addWidget(guankan);
    caozuoLayout->addWidget(leibie);
    caozuoLayout->addWidget(yearTime);
    caozuoLayout->setContentsMargins(10, 5, 10, 5);

    completer = new QCompleter(this);
    completer->setFilterMode(Qt::MatchContains);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setCompletionMode(QCompleter::PopupCompletion);
    searchBar->setCompleter(completer);
    preloadData();
    updateSearchSuggestions();
    connect(completer, QOverload<const QString &>::of(&QCompleter::activated),this, [this](const QString &name) {
        while (QLayoutItem* item = gridLayout->takeAt(0)) {
            if (QWidget* w = item->widget()) { w->hide(); w->deleteLater(); }
            delete item;
        }
        QJsonObject targetObject;
        QStringList files = {"动漫清单.json", "影视清单.json"};
        QDir dir = filepath();
        for (const QString &fileName : files) {
            QFile file(dir.filePath(fileName));
            if (file.open(QIODevice::ReadOnly)) {
                QJsonArray array = QJsonDocument::fromJson(file.readAll()).array();
                for (const auto &val : array) {
                    QJsonObject obj = val.toObject();
                    if (obj["name"].toString() == name) {
                        targetObject = obj;
                        break;
                    }
                }
                file.close();
            }
            if (!targetObject.isEmpty()) break;
        }
        if (!targetObject.isEmpty()) {
            auto* card = new ItemCardWidget(targetObject, lists);
            connect(card, &ItemCardWidget::requestEdit, this, &MikeListUI::showEditDialog);
            gridLayout->addWidget(card, 0, 0);
            }
    });
    connect(searchBar, &QLineEdit::textChanged, this, [this](const QString &text) {
        if (text.isEmpty()) {this->refreshContent(); }
    });

    lists = new QWidget(this);
    lists->setStyleSheet("QWidget { border: none; background: transparent; }");
    scrollArea = new QScrollArea(this);
    scrollArea->setWidget(lists);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->verticalScrollBar()->setStyleSheet(
    "QScrollBar:vertical { background: transparent; width: 6px; }"
       "QScrollBar::handle:vertical { background: #d0d0d0; border-radius: 3px; }"
       "QScrollBar::handle:vertical:hover { background: #b0b0b0; }"
       "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }");
    gridLayout = new QGridLayout(lists);
    gridLayout->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    gridLayout->setSpacing(20);
    gridLayout->setContentsMargins(10, 10, 10, 10);
    scrollArea->verticalScrollBar()->hide(); // 默认隐藏
    scrollArea->installEventFilter(this);

    connect(leibie, &QComboBox::currentTextChanged, this, [this](const QString &text) {
        this->updateYearComboBox(text);
        this->updateSearchSuggestions();
        this->refreshContent();
    });
    connect(guankan, &QComboBox::currentTextChanged, this, [this](const QString &text) {
        this->refreshContent();
    });
    connect(yearTime, &QComboBox::currentTextChanged, this, [this](const QString &text) {
        this->refreshContent();
    });
    connect(action1_1, &QAction::triggered, this, [this]() {
        QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
        QDir tempImgDir(cacheDir + "/tempImg");
        if (!tempImgDir.exists()) {
            qDebug() << "缓存目录不存在，无需清理。";
            return;
        }
        QSet<QString> validNames;
        QStringList jsonFiles = {"动漫清单.json", "影视清单.json"};
        QDir dataDir = filepath();
        for (const QString &fileName : jsonFiles) {
            QFile file(dataDir.filePath(fileName));
            if (file.open(QIODevice::ReadOnly)) {
                QJsonArray array = QJsonDocument::fromJson(file.readAll()).array();
                for (const auto &val : array) {
                    QString name = val.toObject().value("name").toString();
                    if (!name.isEmpty()) {
                        QString safeName = name.replace("/", "_").replace("\\", "_");
                        validNames.insert(safeName);
                    }
                }
                file.close();
            }
        }
        QFileInfoList fileList = tempImgDir.entryInfoList(QDir::Files | QDir::NoDotAndDotDot);
        int deleteCount = 0;
        for (const QFileInfo &fileInfo : fileList) {
            QString baseName = fileInfo.baseName();
            if (!validNames.contains(baseName)) {
                if (QFile::remove(fileInfo.absoluteFilePath())) {
                    qDebug() << "已删除无效缓存文件:" << fileInfo.fileName();
                    deleteCount++;
                }
            }
        }
        QMessageBox::information(this, "清理完成", QString("成功清理了 %1 个无效的图片缓存文件。").arg(deleteCount));
    });
    connect(action1_2, &QAction::triggered, this, [this]() {
        auto result = QMessageBox::warning(this, "确认清空", "确定要清空所有数据吗？\n此操作不可恢复。",
            QMessageBox::Yes | QMessageBox::No);
        if (result == QMessageBox::No) return;
        QString cachePath = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
        QDir cacheDir(cachePath);
        if (cacheDir.exists()) {
            if (cacheDir.removeRecursively()) {
                qDebug() << "所有缓存已彻底清空";
            }
        }
        m_selectedPath = "";
        m_itemData = QJsonObject();
        resetToDefaultUI();
        QMessageBox::information(this, "完成", "已彻底清空缓存目录。");
        refreshContent();
    });
    connect(action2_1, &QAction::triggered, this, [this]() {
        QString filePath = QFileDialog::getOpenFileName(this, "选择Excel文件",
            m_selectedPath.isEmpty() ? QDir::homePath() : m_selectedPath, "Excel Files (*.xlsx *.xls)");
        if (!filePath.isEmpty()) {this->importAndRefresh(filePath);}
    });
    connect(action2_2, &QAction::triggered, this, [this]() {
        QJsonObject addData;
        addData.insert("action", "add");
        addData.insert("id", "");
        showEditDialog(addData);
    });
    connect(action2_3, &QAction::triggered, this, [this]() {
        QString dirPath = QFileDialog::getExistingDirectory(this, "选择导出文件夹", QDir::homePath());
        if (!dirPath.isEmpty()) {
            new data_output(dirPath);
        }
    });
    connect(itemEditBtn, &QPushButton::clicked, this, [this]() {
        QJsonObject opData = m_itemData;
        opData.insert("action", "modify");
        showEditDialog(opData);
    });
    connect(itemDelBtn, &QPushButton::clicked, this, [this]() {
        QString itemName = m_itemData.value("name").toString("未知条目");
        QString info = QString("确定要删除 “%1” 吗？").arg(itemName);
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this->window(), "确认删除", info, QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No) return;
        QJsonObject opData = m_itemData;
        opData.insert("action", "delete");
        showEditDialog(opData);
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
    connect(Excel_btn, &QPushButton::clicked, this, [this]() {
        qDebug()<<"要打开的Excel:"<<m_selectedPath;
        if (m_selectedPath.isEmpty()) {return; }
        QDesktopServices::openUrl(QUrl::fromLocalFile(m_selectedPath));
    });
    updateYearComboBox(leibie->currentText());
    readAbsoluteLastPath();
}

void MikeListUI::importAndRefresh(const QString& filePath) {
    //windows 将其移动位置：
    m_selectedPath = filePath;
    if (filePath.isEmpty()) return;
    auto *dataWorker = new MikeListData(filePath);
    connect(dataWorker, &MikeListData::dataImportFinished, this, [this, dataWorker, filePath](bool success) {
        if (success) {
            saveLastImportPath(filePath);
            this->refreshContent();
        }
        dataWorker->deleteLater();
    });
}

void MikeListUI::saveLastImportPath(const QString &path) {
    QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QString jsonPath = QDir(cacheDir).filePath("path_config.json");
    QJsonArray historyArray;
    QFile readFile(jsonPath);
    if (readFile.open(QIODevice::ReadOnly)) {
        QJsonDocument doc = QJsonDocument::fromJson(readFile.readAll());
        if (doc.isObject()) {
            historyArray = doc.object().value("history").toArray();
        }
        readFile.close();
    }
    for (int i = 0; i < historyArray.size(); ++i) {
        if (historyArray.at(i).toObject().value("path").toString() == path) {
            historyArray.removeAt(i);
            break;
        }
    }

    QJsonObject newEntry;
    newEntry["import_time"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    newEntry["path"] = path;
    historyArray.prepend(newEntry);
    while (historyArray.size() > 5) {
        historyArray.removeLast();
    }
    QJsonObject root;
    root["history"] = historyArray;
    QFile writeFile(jsonPath);
    if (writeFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        writeFile.write(QJsonDocument(root).toJson());
        writeFile.close();
    }
}

void MikeListUI::readAbsoluteLastPath() {
    QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QString jsonPath = QDir(cacheDir).filePath("path_config.json");
    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "配置文件不存在，加载本地缓存...";
        this->refreshContent();
        return;
    }
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    bool pathLoaded = false;
    if (doc.isObject()) {
        QJsonObject root = doc.object();
        QJsonArray historyArray = root.value("history").toArray();
        if (!historyArray.isEmpty()) {
            QJsonObject lastEntry = historyArray.at(0).toObject();
            QString savedPath = lastEntry.value("path").toString();
            if (!savedPath.isEmpty() && QFile::exists(savedPath)) {
                m_selectedPath = savedPath; // 更新成员变量
                qDebug() << "成功获取历史路径：" << m_selectedPath;
                pathLoaded = true;
            } else {
                qDebug() << "历史路径已失效或文件被删除：" << savedPath;
            }
        }
    }
    this->refreshContent();
}

bool MikeListUI::eventFilter(QObject *obj, QEvent *event) {
    if (obj == scrollArea) {
        if (event->type() == QEvent::Enter) {
            scrollArea->verticalScrollBar()->show();
        } else if (event->type() == QEvent::Leave) {
            scrollArea->verticalScrollBar()->hide();
        }
    }
    return QWidget::eventFilter(obj, event);
}

void MikeListUI::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int targetHeight = height() / 3;
    int margin = 15;
    QRect targetRect = QRect(0, 0, width(), targetHeight).adjusted(margin, margin, -margin, -margin);
    if (m_backgroundPixmap.isNull()) {
        m_backgroundPixmap = QPixmap(":/APP_resources/animeList_default.jpeg");
    }
    if (!m_backgroundPixmap.isNull()) {
        QPixmap scaledPixmap = m_backgroundPixmap.scaled(targetRect.size(),Qt::KeepAspectRatioByExpanding,Qt::SmoothTransformation);
        painter.setBrush(scaledPixmap);
        painter.setBrushOrigin(targetRect.topLeft());
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(targetRect, 10, 10);
    }
    QLinearGradient gradient(0, 0, width(), 0);
    gradient.setColorAt(0.0, QColor(255, 255, 255, 225));
    gradient.setColorAt(0.8, QColor(255, 255, 255, 80));
    gradient.setColorAt(1.0, Qt::transparent);
    painter.setBrush(gradient);
    painter.drawRoundedRect(targetRect, 10, 10);
}

void MikeListUI::resizeEvent(QResizeEvent *event) {
    int margin = 15;
    int targetHeight = height() / 3;
    int spacing = 10;
    container->setGeometry(margin, margin, width() - 2 * margin, targetHeight - 2 * margin);
    int caozuoY = container->geometry().bottom() + spacing;
    caozuo->setGeometry(margin, caozuoY, width() - 2 * margin, 50);
    int scrollY = caozuo->geometry().bottom() + spacing;
    int scrollWidth = width() - 2 * margin;
    int scrollHeight = height() - scrollY - margin;
    scrollArea->setGeometry(margin, scrollY, scrollWidth, scrollHeight);
    static int lastWidth = 0;
    if (qAbs(this->width() - lastWidth) > 50) {
        refreshContent(scrollWidth);
        lastWidth = this->width();
    }
}

QDir MikeListUI::filepath() {
    QString cacheDir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QDir dir(cacheDir);
    if (!dir.exists()) {
        qDebug()<<"错误：未找到文件路径！";
    }
    return dir;
}

void MikeListUI::updateYearComboBox(const QString &category) const {
    yearTime->blockSignals(true); // 1. 阻止信号触发，避免在更新列表时反复调用刷新逻辑
    yearTime->clear();
    yearTime->addItem("全部");
    QDir dir = filepath();
    QString targetFile = (category == "二次元") ? "动漫清单.json" : "影视清单.json";
    QString fullPath = dir.filePath(targetFile);

    QFile file(fullPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "无法打开文件:" << fullPath;
        yearTime->blockSignals(false);
        return;
    }
    QByteArray data = file.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) return;
    QJsonArray array = doc.array();
    QSet<QString> yearSet;
    for (const auto &value : array) {
        QJsonObject obj = value.toObject();
        if (obj.contains("RecordYear")) {
            QString fullDate = obj["RecordYear"].toString();
            QString year = fullDate.left(4);
            if (!year.isEmpty() && year.at(0).isDigit()) {
                yearSet.insert(year);
            }
        }
    }

    QStringList yearList = yearSet.values();
    std::ranges::sort(yearList, std::greater<>());
    yearTime->addItems(yearList);
    yearTime->blockSignals(false);
}

void MikeListUI::refreshContent(int scrollWidth) {
    while (QLayoutItem* item = gridLayout->takeAt(0)) {
        if (QWidget* w = item->widget()) {
            w->hide();
            w->deleteLater();
        }
        delete item;
    }
    QString currentCategory = leibie->currentText();
    QString currentStatus = guankan->currentText();
    QString currentYear = yearTime->currentText();

    QDir dir = filepath();
    QString targetFile = (currentCategory == "二次元") ? "动漫清单.json" : "影视清单.json";
    QFile file(dir.filePath(targetFile));

    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "无法打开文件:" << targetFile;
        return;
    }

    QJsonArray dataArray = QJsonDocument::fromJson(file.readAll()).array();
    file.close();
    int availableWidth = (scrollWidth > 0) ? scrollWidth : scrollArea->viewport()->width();

    int cardWidth = 350;
    int spacing = gridLayout->spacing();
    if (spacing < 0) spacing = 20;
    int columns = qMax(1, availableWidth / (cardWidth + spacing));
    int displayCount = 0;
    for (const auto &value : dataArray) {
        QJsonObject obj = value.toObject();
        QString itemStatus = obj["ifWatched"].toString();
        if (itemStatus=="正在观看") headerUI(obj);
        if (currentStatus != "全部" && itemStatus != currentStatus) continue;
        QString itemYear = obj["RecordYear"].toString().left(4);
        if (currentYear != "全部" && itemYear != currentYear) continue;
        auto* card = new ItemCardWidget(obj, lists);
        connect(card, &ItemCardWidget::requestEdit, this, &MikeListUI::showEditDialog);
        gridLayout->addWidget(card, displayCount / columns, displayCount % columns);
        displayCount++;
    }
    lists->adjustSize();
}

void MikeListUI::headerUI(const QJsonObject &data) {
    QString imgUrlStr = data.value("illustration").toString();
    QString localpath = data.value("local_cache_path").toString();
    QString itemName = data.value("name").toString();
    QString fullTags = data.value("tag").toString();

    this->m_itemData = data;
    textLabel->setText(itemName);
    tagLabel->setText(fullTags);
    tagLabel->setStyleSheet("background-color: #FFD700; color: white; padding: 2px 6px; border-radius: 3px; font-size: 15px; font-weight: bold;");
    const QString defaultImg = ":APP_resources/animeList_default.jpeg";
    if (!localpath.isEmpty() && QFile::exists(localpath)) {
        updateImages(localpath);
    } else {
        updateImages(defaultImg);
        ImageManager::instance().loadImage(imgUrlStr, localpath, this, "onImageDownloaded");
        if (!localpath.isEmpty() && QFile::exists(localpath)) {
            updateImages(localpath);
        }
    }
    itemEditBtn->show();
    itemDelBtn->show();
    itemJumpBtn->show();
}

void MikeListUI::updateImages(const QString &path) {
    QPixmap pix(path);
    if (!pix.isNull()) {
        imageLabel->setPixmap(pix.scaled(imageLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        m_backgroundPixmap = pix;
        this->update();
    }
}

void MikeListUI::onImageDownloaded(const QString &path, bool success) {
    if (success) {
        updateImages(path);
    }
}

void MikeListUI::showEditDialog(const QJsonObject &data) {
    QString action = data.value("action").toString();
    if (action == "delete") {
        auto *worker = new newaddmotify(data);
        connect(worker, &newaddmotify::finishedSuccess, this, [this]() {
            this->importAndRefresh(m_selectedPath);
        });
        return;
    }
    auto *editDlg = new newItemAdd(this);
    editDlg->setAttribute(Qt::WA_DeleteOnClose);
    editDlg->setWindowModality(Qt::WindowModal);
    connect(editDlg, &newItemAdd::dataChanged, this, [this]() {
        qDebug() << "数据操作成功，执行 UI 刷新: "<<m_selectedPath;
        this->importAndRefresh(m_selectedPath);
    });
    if (!data.isEmpty()) {
        editDlg->initData(data);
        editDlg->setWindowTitle("修改影视清单");
    } else {
        editDlg->setWindowTitle("新增影视清单");
    }
    editDlg->show();
}

void MikeListUI::preloadData() {
    QStringList categories = {"二次元", "影视"};
    QDir dir = filepath();

    for (const QString &cat : categories) {
        QString fileName = (cat == "二次元") ? "动漫清单.json" : "影视清单.json";
        QString fullPath = dir.absoluteFilePath(fileName);
        categoryCache[cat] = getNameListFromJson(fullPath);
    }
}

QStringList MikeListUI::getNameListFromJson(const QString &filePath) {
    QStringList names;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) return names;

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (doc.isArray()) {
        QJsonArray array = doc.array();
        for (const QJsonValue &value : array) {
            QJsonObject obj = value.toObject();
            if (obj.contains("name")) {
                names << obj.value("name").toString();
            }
        }
    }
    return names;
}

void MikeListUI::updateSearchSuggestions() const {
    QStringList allSuggestions;
    QMapIterator<QString, QStringList> i(categoryCache);
    while (i.hasNext()) {
        i.next();
        allSuggestions << i.value();
    }
    allSuggestions.removeDuplicates();
    auto *model = qobject_cast<QStringListModel*>(completer->model());
    if (model) {
        model->setStringList(allSuggestions);
    } else {
        completer->setModel(new QStringListModel(allSuggestions, completer));
    }
}

void MikeListUI::resetToDefaultUI() {
    textLabel->setText("欢迎使用Mike清单");
    QPixmap pix(":APP_resources/animeList_default.jpeg");
    if (!pix.isNull()) {
        imageLabel->setPixmap(pix.scaled(imageLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        m_backgroundPixmap = pix;
    }
    tagLabel->setText("");
    tagLabel->setStyleSheet("background: transparent;"); // 隐藏背景色
    itemEditBtn->hide();
    itemDelBtn->hide();
    itemJumpBtn->hide();
    this->update();
}


