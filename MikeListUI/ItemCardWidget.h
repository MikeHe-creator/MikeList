//
// Created by hsyubuntu on 3/2/26.
//

#ifndef UNTITLED_ITEMCARDWIDGET_H
#define UNTITLED_ITEMCARDWIDGET_H

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFile>
#include <QJsonObject>
#include <QDir>

#include "MikeListUI.h"


class ItemCardWidget : public QWidget {
    Q_OBJECT
public:
    explicit ItemCardWidget(const QJsonObject &data, QWidget *parent = nullptr);

public slots:
    void onImageLoaded(const QString &path, bool success);

private:
    QVBoxLayout *itemRightLayout;
    QHBoxLayout *itemBtnLayout, *tagLayout, *mainLayout;
    QLabel *itemTitleLabel, *itemCoverLabel, *tagLabel;
    QPushButton *itemEditBtn, *itemDelBtn, *itemJumpBtn;
    QString m_selectedPath;
    QJsonObject m_itemData;
signals:
    void editClicked();
    void requestEdit(const QJsonObject &data);
    void requestDelete(const QJsonObject &data);

};


#endif //UNTITLED_ITEMCARDWIDGET_H