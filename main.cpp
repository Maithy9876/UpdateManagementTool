#include "mainwindow.h"
#include <QApplication>
#include <QScreen>
#include <QFont>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Application-wide font
    QFont appFont("Segoe UI", 10);
    app.setFont(appFont);

    app.setApplicationName("Update Management Tool");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("NPCIL");

    MainWindow w;
    w.setWindowTitle("Update Management Tool — NPCIL Control Systems");
    w.setMinimumSize(660, 720);
    w.resize(700, 780);

    // Center on screen
    const QScreen *screen = QApplication::primaryScreen();
    const QRect screenGeometry = screen->availableGeometry();
    w.move(
        (screenGeometry.width()  - w.width())  / 2,
        (screenGeometry.height() - w.height()) / 2
        );

    w.show();
    return app.exec();
}