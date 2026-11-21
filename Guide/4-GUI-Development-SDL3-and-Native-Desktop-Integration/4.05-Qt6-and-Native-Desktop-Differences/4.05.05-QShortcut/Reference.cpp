//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.05] QShortcut
//! ============================================================================
/// Index category: Actions and Tray
/// Header / Library: Qt Widgets and Qt Gui · Qt6::Widgets

//! Signature / Prototype
/// explicit QShortcut(QObject* parent);

//! Definition and cost
/// Routes a key sequence within the selected Qt shortcut context. Widget or application scope
/// remains inside the application.

//! Parameters, return value and failure states
/// Create with a suitable parent, then set the key and context. Handle ambiguous activation when
/// needed.
/// Emits activated or activatedAmbiguously according to the match. Global desktop registration
/// uses a separate native adapter.

//! Platform and build
/// Windows, Linux and macOS · Qt Widgets
/// From the repository root: cmake --build build --target guide_4_05_05
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.05-QShortcut/Example.cpp
