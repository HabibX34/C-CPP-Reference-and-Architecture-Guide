//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.02] QMainWindow
//! ============================================================================
/// Index category: Application and Window
/// Header / Library: Qt Widgets and Qt Gui · Qt6::Widgets

//! Signature / Prototype
/// explicit QMainWindow(QWidget* parent = nullptr, Qt::WindowFlags flags = Qt::WindowFlags());

//! Definition and cost
/// A top-level widget with central-widget, menu, toolbar and dock infrastructure. Qt parent
/// ownership can manage child widgets.

//! Parameters, return value and failure states
/// Supply optional parent and flags. Assign a central widget when using the main window layout.
/// Construction creates the C++ widget. Showing it connects native window state as needed.

//! Platform and build
/// Windows, Linux and macOS · Qt Widgets
/// From the repository root: cmake --build build --target guide_4_05_02
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.02-QMainWindow/Example.cpp
