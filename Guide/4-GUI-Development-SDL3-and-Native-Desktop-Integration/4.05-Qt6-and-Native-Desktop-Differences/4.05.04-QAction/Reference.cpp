//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.04] QAction
//! ============================================================================
/// Index category: Actions and Tray
/// Header / Library: Qt Widgets and Qt Gui · Qt6::Widgets

//! Signature / Prototype
/// explicit QAction(const QString& text, QObject* parent = nullptr);

//! Definition and cost
/// Represents an action reusable in menus, toolbars or shortcuts. Triggered emits the action
/// signal.

//! Parameters, return value and failure states
/// Pass text and an optional QObject parent. Connect the signal to UI-owned state.
/// The action is valid while its QObject lives. Parent destruction can release it.

//! Platform and build
/// Windows, Linux and macOS · Qt Widgets
/// From the repository root: cmake --build build --target guide_4_05_04
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.04-QAction/Example.cpp
