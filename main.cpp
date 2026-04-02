#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include "MikeListUI/MikeListUI.h"

void customMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    qInstallMessageHandler(customMessageHandler);
    QApplication::setStyle("Fusion");
    QApplication::setApplicationName("MikeList");
    QApplication::setApplicationVersion("0.0.1");

    qDebug() << "Application started, log system initialized.";

    QWidget window;
    MikeListUI mike_list_ui;
    mike_list_ui.resize(1200, 900);
    mike_list_ui.show();
    return QApplication::exec();
}
