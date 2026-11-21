//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.16] UiIntegrationTests
//! ============================================================================
/// Index category: Portability Boundaries
/// Header / Library: main.cpp · guide desktop adapter contracts

//! Signature / Prototype
/// struct UiIntegrationTests;

//! Definition and cost
/// Checks the application state transitions with fake adapters before native smoke tests.

//! Parameters, return value and failure states
/// Exercise unavailable tray, denied shortcut and normal command activation. Run real platform
/// sessions separately.
/// Returns a pass/fail result. Fake adapters cannot establish OS registration or compositor
/// support.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_4_05_16
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.16-UiIntegrationTests/Example.cpp
