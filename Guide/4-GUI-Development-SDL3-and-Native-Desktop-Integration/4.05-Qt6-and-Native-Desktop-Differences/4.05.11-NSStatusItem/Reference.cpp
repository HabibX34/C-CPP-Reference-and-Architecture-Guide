//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.11] NSStatusItem
//! ============================================================================
/// Index category: macOS Status and Hotkeys
/// Header / Library: <AppKit/AppKit.h> and <Carbon/Carbon.h> · AppKit and Carbon frameworks

//! Signature / Prototype
/// - (NSStatusItem *)statusItemWithLength:(CGFloat)length; // NSStatusBar method

//! Definition and cost
/// Represents an item hosted in the macOS menu bar. A menu or button action can provide app
/// commands.

//! Parameters, return value and failure states
/// Create via NSStatusBar, retain it and configure its button or menu. Remove it during explicit
/// shutdown.
/// Returns the created item. Visibility depends on menu-bar state and platform behavior.

//! Platform and build
/// macOS · Xcode command line tools and desktop session
/// From the repository root: cmake --build build --target guide_4_05_11
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.11-NSStatusItem/Example.mm
