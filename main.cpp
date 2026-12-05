#include <QApplication>
#include "widget.h"
#include <QGuiApplication>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Widget w;
    w.show();
    w.setWindowTitle("Stock Pulse");
    return a.exec();
}
