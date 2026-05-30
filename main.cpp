#include "MainMenu.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainMenu window;
    window.show();
    return app.exec();
    
}

