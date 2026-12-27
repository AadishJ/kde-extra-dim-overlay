#include "Config.h"
#include "Controller.h"
#include "PowerDevil.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("kde-extra-dim-overlay");
    app.setDesktopFileName("kde-extra-dim-overlay");
    app.setQuitOnLastWindowClosed(false);

    if (app.arguments().contains("--restore-keys")) {
        PowerDevil::restoreBrightnessKeys();
        return 0;
    }

    Config::createIfMissing();
    PowerDevil::releaseBrightnessKeys();
    Controller controller;
    return app.exec();
}
