//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.03] QWindow
//! ============================================================================
/// Index category: Application and Window
/// Header / Library: Qt Widgets and Qt Gui · Qt6::Widgets

//! Signature / Prototype
/// explicit QWindow(QScreen* screen = nullptr);

//! Definition and cost
/// Represents a native-window abstraction below QWidget layout. Creation and surface capabilities
/// depend on the backend.

//! Parameters, return value and failure states
/// Select an optional screen. Access widget windowHandle only when the backing window exists.
/// Native handle, pixel ratio and exposure can change. Query them at the relevant lifecycle
/// event.

//! Platform and build
/// Windows, Linux and macOS · Qt Widgets
/// From the repository root: cmake --build build --target guide_4_05_03
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.03-QWindow/Example.cpp
