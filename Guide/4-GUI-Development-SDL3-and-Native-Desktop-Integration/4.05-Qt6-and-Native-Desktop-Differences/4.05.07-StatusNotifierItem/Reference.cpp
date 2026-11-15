//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.07] StatusNotifierItem
//! ============================================================================
/// Index category: Linux Desktop Integration
/// Header / Library: Qt Widgets and Qt Gui · Qt6::Widgets

//! Signature / Prototype
/// // D-Bus interface org.kde.StatusNotifierItem, with watcher registration.

//! Definition and cost
/// Publishes tray item properties and activation methods via desktop D-Bus conventions. A host or
/// watcher is required.

//! Parameters, return value and failure states
/// Register the item with the watcher or use Qt's tray backend. Keep service and object lifetimes
/// tied to the application.
/// A desktop without a compatible watcher may display no tray icon.

//! Platform and build
/// Windows, Linux and macOS · Qt Widgets
/// From the repository root: cmake --build build --target guide_4_05_07
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.07-StatusNotifierItem/Example.cpp
/// Qt owns the StatusNotifierItem integration. This listing uses QSystemTrayIcon rather than
/// implementing that D-Bus protocol itself; availability is checked at runtime.
