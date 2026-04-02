//
// Created by hsyubuntu on 2/21/26.
//

#ifndef UNTITLED_MIKELISTUI_H
#define UNTITLED_MIKELISTUI_H

#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QPainter>
#include <QComboBox>
#include <QMenu>
#include <QToolButton>
#include <QFileDialog>
#include <filesystem>
#include <iostream>
#include <QJsonArray>
#include <QScrollArea>
#include <QGridLayout>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QCryptographicHash>
#include <QStandardPaths>
#include <QScrollBar>
#include <QPainterPath>
#include <QJsonObject>
#include <QMessageBox>
#include <QDesktopServices>
#include <QCompleter>
#include <QStringListModel>
#include <QAbstractItemView>
#include <QDir>


class MikeListUI : public QWidget {
    Q_OBJECT

public:
    explicit MikeListUI(QWidget *parent = nullptr);
    static QDir filepath();
    void importAndRefresh(const QString& filePath);
    static void saveLastImportPath(const QString &path);

public slots:
    void onImageDownloaded(const QString &path, bool success);

private:
    QWidget *container,*tagsFu, *caozuo, *lists;
    QLabel *textLabel, *imageLabel, *tagLabel;
    QLineEdit *searchBar;
    QPushButton *Excel_btn, *itemEditBtn, *itemDelBtn, *itemJumpBtn;
    QToolButton *Settings_btn;
    QHBoxLayout *hLayout,*caozuoLayout, *bodyLayout, *itemBtnLayout;
    QVBoxLayout *containerLayout, *rightContentLayout;
    QComboBox *guankan, *leibie, *yearTime;
    QMenu *settingsMenu,*settingsClear1, *data_manage;
    QString m_selectedPath;
    QJsonObject m_itemData;
    QScrollArea *scrollArea;
    QGridLayout *gridLayout;
    QCompleter *completer;

    [[nodiscard]] int getTargetHeight() const { return height() / 3; };
    void updateYearComboBox(const QString &category) const;
    void updateImages(const QString &path);
    void readAbsoluteLastPath();
    QPixmap m_backgroundPixmap;
    QMap<QString, QStringList> categoryCache;
    void preloadData();
    void updateSearchSuggestions() const;
    static QStringList getNameListFromJson(const QString &filePath);
    void resetToDefaultUI();

private slots:
    void showEditDialog(const QJsonObject &data);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void refreshContent(int scrollWidth =1170) ;

    void headerUI(const QJsonObject &data) ;
    bool eventFilter(QObject *obj, QEvent *event) override;
};


#endif