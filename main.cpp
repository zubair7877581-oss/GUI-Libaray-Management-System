#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    MainWindow w;
    w.setWindowTitle("Library Management System - 5 Minutes Borrow System");
    w.show();
    return a.exec();
}