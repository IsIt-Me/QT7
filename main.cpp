#include <QApplication>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    // Цикл событий обязателен: именно он доставляет события фильтрам,
    // event() и обработчикам, и выполняет хоткеи.
    return app.exec();
}
