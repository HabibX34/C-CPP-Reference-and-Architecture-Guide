//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.13] UnregisterEventHotKey
//! ============================================================================
/// Index category: macOS Status and Hotkeys
/// Header / Library: <AppKit/AppKit.h> and <Carbon/Carbon.h> · AppKit and Carbon frameworks

//! Signature / Prototype
/// OSStatus UnregisterEventHotKey(EventHotKeyRef hotKey);

//! Definition and cost
/// Releases a Carbon hotkey registration.

//! Parameters, return value and failure states
/// Pass the live reference from successful registration. Remove handlers after unregistering.
/// Returns OSStatus. Treat the reference as released on successful unregister.

//! Platform and build
/// macOS · Xcode command line tools and desktop session
/// From the repository root: cmake --build build --target guide_4_05_13
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.13-UnregisterEventHotKey/Example.mm
