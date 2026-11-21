//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.06] QSystemTrayIcon
//! ============================================================================
/// Index category: Actions and Tray
/// Header / Library: Qt Widgets and Qt Gui · Qt6::Widgets

//! Signature / Prototype
/// explicit QSystemTrayIcon(const QIcon& icon, QObject* parent = nullptr);

//! Definition and cost
/// Provides a Qt abstraction for system tray presentation. Backend support depends on the desktop
/// and notification area.

//! Parameters, return value and failure states
/// Pass a valid icon and optional parent. Check isSystemTrayAvailable and provide a normal window
/// fallback.
/// Tray availability can vary while running. Activation behavior is platform-dependent.

//! Platform and build
/// Windows, Linux and macOS · Qt Widgets
/// From the repository root: cmake --build build --target guide_4_05_06
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.06-QSystemTrayIcon/Example.cpp
