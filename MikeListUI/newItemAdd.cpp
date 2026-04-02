//
// Created by hsyubuntu on 3/4/26.
//

#include "newItemAdd.h"
#include "../MikeDataMG/newaddmotify.h"

newItemAdd::newItemAdd(QWidget *parent) : QWidget(parent) {
    this->setWindowTitle("修改清单");
    this->resize(450, 550);
    this->setWindowFlags(Qt::Window);
    this->setStyleSheet("background-color: #F9F9FB; font-family: 'Segoe UI', 'Microsoft YaHei';");

    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(15);

    formLayout = new QFormLayout();
    formLayout->setVerticalSpacing(10);
    formLayout->setLabelAlignment(Qt::AlignLeft);
    mainLayout->addLayout(formLayout);

    QString editStyle =
        "QLineEdit, QComboBox, QDateEdit { "
        "   border: 1px solid #DCDFE6; "
        "   border-radius: 6px; "
        "   padding: 8px; "
        "   background: white; "
        "   selection-background-color: #BC00ED; "
        "} "
        "QWidget:focus { border: 1px solid #BC00ED; }"
        "QComboBox { "
        "   padding-right: 20px; " // 为箭头留出空间
        "} "
        "QComboBox::drop-down, QDateEdit::drop-down { "
        "   subcontrol-origin: padding; "
        "   subcontrol-position: top right; "
        "   width: 25px; "
        "   border-left: none; " // 去掉左侧那条竖线
        "   border-top-right-radius: 6px; "
        "   border-bottom-right-radius: 6px; "
        "   background: transparent; "
        "} "
        "QAbstractItemView { "
        "   border: 1px solid #DCDFE6; "
        "   selection-background-color: #BC00ED; "
        "   outline: none; "
        "} "
        "QComboBox::down-arrow, QDateEdit::down-arrow {"
        "   image: url(:/APP_resources/icons/arrow-down.png);"
        "   width: 12px;"
        "   height: 12px;"
        "}";

    nameInput = new QLineEdit(this);
    nameInput->setPlaceholderText("请输入影片全名...");
    nameInput->setStyleSheet(editStyle);

    tagInput = new QLineEdit(this);
    tagInput->setPlaceholderText("动作, 冒险, 科幻...");
    tagInput->setStyleSheet(editStyle);

    picInput = new QLineEdit(this);
    picInput->setPlaceholderText("http://...");
    picInput->setStyleSheet(editStyle);

    select0Input = new QComboBox(this);
    select0Input->addItems({"二次元", "影视剧"});
    select0Input->setStyleSheet(editStyle);

    selectInput = new QComboBox(this);
    selectInput->addItems({"未观看", "已观看", "正在观看"});
    selectInput->setStyleSheet(editStyle);

    dateInput = new QDateEdit(this);
    dateInput->setCalendarPopup(true);
    dateInput->setDisplayFormat("yyyy/MM/dd");
    dateInput->setDate(QDate::currentDate());
    dateInput->setStyleSheet(editStyle);

    watchInput = new QLineEdit(this);
    watchInput->setPlaceholderText("在线播放或本地路径");
    watchInput->setStyleSheet(editStyle);
    auto setupValidationRow = [this](const QString &labelText, QWidget *input) {
        rowContainer = new QHBoxLayout();
        rowContainer->addWidget(input);
        auto *errLabel = new QLabel("⚠️", this);
        errLabel->setStyleSheet("color: red; font-size: 16px; font-weight: bold;");
        errLabel->setFixedWidth(20);
        errLabel->setVisible(false);
        rowContainer->addWidget(errLabel);
        this->errorIcons[input] = errLabel;
        this->formLayout->addRow(labelText, rowContainer);
        if (auto *le = qobject_cast<QLineEdit*>(input))
            connect(le, &QLineEdit::textChanged, this, &newItemAdd::validateAll);
        if (auto *cb = qobject_cast<QComboBox*>(input))
            connect(cb, &QComboBox::currentTextChanged, this, &newItemAdd::validateAll);
        if (auto *de = qobject_cast<QDateEdit*>(input))
            connect(de, &QDateEdit::dateChanged, this, &newItemAdd::validateAll);
    };

    setupValidationRow("影视名称", nameInput);
    setupValidationRow("影视标签", tagInput);
    setupValidationRow("版绘网址", picInput);
    setupValidationRow("影视分类", select0Input);
    setupValidationRow("观看情况", selectInput);
    setupValidationRow("登记时间", dateInput);
    setupValidationRow("观看地址", watchInput);

    mainLayout->addStretch();

    saveBtn = new QPushButton("保存修改", this);
    saveBtn->setMinimumHeight(45);
    mainLayout->addWidget(saveBtn);
    connect(saveBtn, &QPushButton::clicked, this, [this]() {
        this->validateAll();
        if (!saveBtn->isEnabled()) return;
        QString cleanedTags = tagInput->text().replace("，", ",");
        m_saveData.insert("name", nameInput->text());
        m_saveData.insert("tag", cleanedTags);
        m_saveData.insert("illustration", picInput->text());
        m_saveData.insert("splx", select0Input->currentText());
        m_saveData.insert("ifWatched", selectInput->currentText());
        m_saveData.insert("RecordYear", dateInput->date().toString("yyyy/MM/dd"));
        m_saveData.insert("source", watchInput->text());
        m_saveData.insert("id", m_currentId);
        auto *worker = new newaddmotify(m_saveData);
        connect(worker, &newaddmotify::finishedSuccess, this, [this]() {
            qDebug() << "Worker 成功，触发 dataChanged 并关闭窗口";
            emit dataChanged();
            this->close(); // 此时关闭是安全的
        });
        this->hide();
    });
    validateAll();
}

void newItemAdd::initData(const QJsonObject &data) {
    m_currentId = data.value("id").toString("");
    QString name = data.value("name").toString();
    QString tags = data.value("tag").toString();
    QString illustration = data.value("illustration").toString();
    QString dateStr = data.value("RecordYear").toString();
    QString ifWatched = data.value("ifWatched").toString();
    QString source = data.value("source").toString();
    QString splx = data.value("splx").toString();
    nameInput->setText(name);
    tagInput->setText(tags);
    picInput->setText(illustration);
    watchInput->setText(source);
    select0Input->setCurrentText(splx);
    selectInput->setCurrentText(ifWatched);
    QDate dateObj = QDate::fromString(dateStr, "yyyy/MM/dd");
    if (dateObj.isValid()) {
        dateInput->setDate(dateObj);
    } else {
        dateInput->setDate(QDate::currentDate());
    }
    qDebug() << "数据已载入界面";
}

void newItemAdd::validateAll() {
    auto shouldShowError = [this](bool isValid, QWidget* input) {
        if (isValid) return false;
        if (m_wasValidated) return true;
        if (auto* le = qobject_cast<QLineEdit*>(input)) return !le->text().isEmpty();
        return false;
    };

    bool nameOk  = newaddmotify::isNameValid(nameInput->text());
    bool tagOk   = newaddmotify::isTagValid(tagInput->text());
    bool urlOk   = newaddmotify::isUrlValid(picInput->text());

    errorIcons[nameInput]->setVisible(shouldShowError(nameOk, nameInput));
    errorIcons[nameInput]->setToolTip("影视名称不能为空！"); // 显式设置
    errorIcons[tagInput]->setVisible(shouldShowError(tagOk, tagInput));
    errorIcons[tagInput]->setToolTip("请至少输入一个标签！");
    errorIcons[picInput]->setVisible(shouldShowError(urlOk, picInput));
    errorIcons[picInput]->setToolTip("网址必须以 http:// 或 https:// 开头");
    bool allOk = nameOk && tagOk && urlOk;
    saveBtn->setEnabled(allOk);
    if (allOk) {
        saveBtn->setStyleSheet("QPushButton { background-color: #BC00ED; color: white; border-radius: 8px; font-weight: bold; }");
    } else {
        saveBtn->setStyleSheet("QPushButton { background-color: #CCCCCC; color: #666666; border-radius: 8px; font-weight: bold; }");
    }
}


