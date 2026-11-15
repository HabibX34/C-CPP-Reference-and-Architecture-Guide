//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.10] NSStatusBar
//! ============================================================================
/// Index category: macOS Status and Hotkeys
/// Header / Library: <AppKit/AppKit.h> and <Carbon/Carbon.h> · AppKit and Carbon frameworks

//! Signature / Prototype
/// + (NSStatusBar *)systemStatusBar;

//! Definition and cost
/// Accesses the system status bar where an accessory app can create a status item.

//! Parameters, return value and failure states
/// Use on the AppKit main thread with an initialized application. Choose a suitable item length.
/// Returns the shared bar object. Retain an owned status item until removal.

//! Platform and build
/// macOS · Xcode command line tools and desktop session
/// From the repository root: cmake --build build --target guide_4_05_10
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.10-NSStatusBar/Example.mm
