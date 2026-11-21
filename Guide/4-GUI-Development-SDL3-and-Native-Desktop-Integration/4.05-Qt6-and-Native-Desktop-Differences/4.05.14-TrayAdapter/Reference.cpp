//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.14] TrayAdapter
//! ============================================================================
/// Index category: Portability Boundaries
/// Header / Library: main.cpp · guide desktop adapter contracts

//! Signature / Prototype
/// struct TrayAdapter;

//! Definition and cost
/// Separates app commands and tray availability from platform-specific icon presentation.

//! Parameters, return value and failure states
/// Initialize on the UI thread. Expose a regular-window fallback if tray registration fails.
/// Returns explicit availability. Commands can still be delivered without a tray.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_4_05_14
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.14-TrayAdapter/Example.cpp
