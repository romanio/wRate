#include "MainWindow.h"
#include <QStyleFactory>
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{

    qDebug() << "Test window";

    QApplication app(argc, argv);
    QApplication::setStyle(QStyleFactory::create("fusion"));

    MainWindow window;
    window.show();
    return app.exec();
}
