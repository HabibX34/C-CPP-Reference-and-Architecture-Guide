//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.07] StatusNotifierItem — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: QApplication owns the GUI event loop. QObject parent ownership handles widgets and
/// actions. A tray is optional at runtime; QSystemTrayIcon delegates to the platform integration,
/// including StatusNotifierItem when supported by the Linux desktop.
/// Expected result: The tray offers Show and Quit where available. Ctrl+G is an application
/// shortcut.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/qt_tray/main.cpp
/// Platform: Windows, Linux and macOS · Qt Widgets
/// Build target: guide_4_05_07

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

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    /// [4.05.01] QApplication: Owns application-level GUI initialization and the main event loop for
    /// widgets. It can consume command-line arguments.
    QApplication app(argc, argv);
    /// [4.05.02] QMainWindow: A top-level widget with central-widget, menu, toolbar and dock
    /// infrastructure. Qt parent ownership can manage child widgets.
    QMainWindow window;
    window.setWindowTitle("Reference desktop");
    window.resize(600, 420);
    auto *text = new QLabel("Ctrl+G brings this window forward");
    window.setCentralWidget(text);
    window.show();
    /// [4.05.03] QWindow: Represents a native-window abstraction below QWidget layout. Creation and
    /// surface capabilities depend on the backend.
    if (const QWindow *native = window.windowHandle())
        text->setToolTip(QString::number(native->devicePixelRatio()));

    const auto show = [&] {
        window.showNormal();
        window.raise();
        window.activateWindow();
    };
    /// [4.05.04] QAction: Represents an action reusable in menus, toolbars or shortcuts. Triggered
    /// emits the action signal.
    QAction open("Show window", &window);
    QAction quit("Quit", &window);
    QMenu menu;
    menu.addAction(&open);
    menu.addAction(&quit);
    QObject::connect(&open, &QAction::triggered, &window, show);
    QObject::connect(&quit, &QAction::triggered, &app, &QApplication::quit);
    /// [4.05.05] QShortcut: Routes a key sequence within the selected Qt shortcut context. Widget or
    /// application scope remains inside the application.
    QShortcut shortcut(&window);
    shortcut.setKey(QKeySequence("Ctrl+G"));
    shortcut.setContext(Qt::ApplicationShortcut);
    QObject::connect(&shortcut, &QShortcut::activated, &window, show);

    const auto glyph = app.style()->standardIcon(QStyle::SP_ComputerIcon);
    /// [4.05.06] QSystemTrayIcon: Provides a Qt abstraction for system tray presentation. Backend
    /// support depends on the desktop and notification area.
    //# [4.05.07] StatusNotifierItem: Publishes tray item properties and activation methods via
    //# desktop D-Bus conventions. A host or watcher is required.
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
