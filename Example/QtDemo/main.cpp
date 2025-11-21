#include <QApplication>
#include "mainwindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    // Set application information
    app.setApplicationName("Whack A Mole Typing Game");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("TypingMaster");

    MainWindow window;
    window.show();

    return app.exec();
}