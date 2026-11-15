//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.01] QApplication
//! ============================================================================
/// Index category: Application and Window
/// Header / Library: Qt Widgets and Qt Gui · Qt6::Widgets

//! Signature / Prototype
/// QApplication(int& argc, char** argv); // documented call form

//! Definition and cost
/// Owns application-level GUI initialization and the main event loop for widgets. It can consume
/// command-line arguments.

//! Parameters, return value and failure states
/// Construct once with argc and argv storage that outlives it. Create widgets on the GUI thread.
/// Application exec returns an exit code. Resources must be destroyed in a compatible order.

//! Platform and build
/// Windows, Linux and macOS · Qt Widgets
/// From the repository root: cmake --build build --target guide_4_05_01
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.01-QApplication/Example.cpp
