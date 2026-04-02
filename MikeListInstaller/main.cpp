//
// Created by hsyubuntu on 3/19/26.
//

#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include "InstallerUI/InstallerUI.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    QApplication::setStyle("Fusion");
    QApplication::setApplicationName("MikeListInstaller");

    QWidget window;
    InstallerUI installer_ui;
    installer_ui.setWindowFlags(installer_ui.windowFlags() & ~Qt::WindowMaximizeButtonHint);
    installer_ui.setFixedSize(700, 400);
    installer_ui.show();
    return QApplication::exec();
}