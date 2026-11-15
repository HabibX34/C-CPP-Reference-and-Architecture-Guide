//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Qt6 tray and application shortcut
//! ============================================================================
/// Target  Windows, Linux and macOS · Qt Widgets
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The tray offers Show and Quit where available. Ctrl+G is an application shortcut.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <QAction>
#include <QApplication>
#include <QKeySequence>
#include <QLabel>
#include <QMainWindow>
#include <QMenu>
#include <QShortcut>
#include <QStyle>
#include <QSystemTrayIcon>
#include <QWindow>

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    QMainWindow window;
    window.setWindowTitle("Reference desktop");
    window.resize(600, 420);
    auto *text = new QLabel("Ctrl+G brings this window forward");
    window.setCentralWidget(text);
    window.show();
    if (const QWindow *native = window.windowHandle())
        text->setToolTip(QString::number(native->devicePixelRatio()));

    const auto show = [&] {
        window.showNormal();
        window.raise();
        window.activateWindow();
    };
    QAction open("Show window", &window);
    QAction quit("Quit", &window);
    QMenu menu;
    menu.addAction(&open);
    menu.addAction(&quit);
    QObject::connect(&open, &QAction::triggered, &window, show);
    QObject::connect(&quit, &QAction::triggered, &app, &QApplication::quit);
    QShortcut shortcut(&window);
    shortcut.setKey(QKeySequence("Ctrl+G"));
    shortcut.setContext(Qt::ApplicationShortcut);
    QObject::connect(&shortcut, &QShortcut::activated, &window, show);

    const auto glyph = app.style()->standardIcon(QStyle::SP_ComputerIcon);
    QSystemTrayIcon tray(glyph);
    if (QSystemTrayIcon::isSystemTrayAvailable()) {
        tray.setContextMenu(&menu);
        tray.setToolTip("Reference desktop");
        QObject::connect(&tray, &QSystemTrayIcon::activated, &window,
                         [&](QSystemTrayIcon::ActivationReason reason) {
                             if (reason == QSystemTrayIcon::Trigger)
                                 show();
                         });
        app.setQuitOnLastWindowClosed(false);
        tray.show();
    }
    return app.exec();
}
