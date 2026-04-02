//
// Created by hsyubuntu on 3/4/26.
//

#ifndef UNTITLED_NEWITEMADD_H
#define UNTITLED_NEWITEMADD_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QJsonObject>
#include <QLineEdit>

class newItemAdd: public QWidget {
    Q_OBJECT

public:
    explicit newItemAdd(QWidget *parent = nullptr);
    void initData(const QJsonObject &data);
    QString m_currentId="";
    signals:
    void dataChanged();
private:
    QVBoxLayout *mainLayout;
    QHBoxLayout *rowContainer;
    QLineEdit *nameInput, *tagInput, *picInput, *watchInput;
    QComboBox *selectInput, *select0Input;
    QDateEdit *dateInput;
    QPushButton *saveBtn;
    QFormLayout *formLayout;
    QJsonObject m_saveData;
    bool m_wasValidated = false;
    QMap<QWidget*, QLabel*> errorIcons;
    void validateAll();
};



#endif //UNTITLED_NEWITEMADD_H