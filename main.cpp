#include <QtWidgets/QApplication>
#include "LimitTimeMode.h"
#include "Bejeweled.h"
#include "SelectMode.h"

int main(int argc, char *argv[])
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication a(argc, argv);
    Bejeweled w;
    w.show();
    return a.exec();
} 
