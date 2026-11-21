//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.12] RegisterEventHotKey
//! ============================================================================
/// Index category: macOS Status and Hotkeys
/// Header / Library: <AppKit/AppKit.h> and <Carbon/Carbon.h> · AppKit and Carbon frameworks

//! Signature / Prototype
/// OSStatus RegisterEventHotKey(UInt32 keyCode, UInt32 modifiers, EventHotKeyID id, EventTargetRef target, OptionBits options, EventHotKeyRef* outRef);

//! Definition and cost
/// Registers a Carbon hotkey that delivers an event to the supplied event target. The OS can
/// reject reserved or already registered combinations.

//! Parameters, return value and failure states
/// Supply hardware virtual key, modifier mask, stable identifier and target. Install a matching
/// event handler.
/// Returns OSStatus and a reference on success. Report registration failure through the
/// application's UI.

//! Platform and build
/// macOS · Xcode command line tools and desktop session
/// From the repository root: cmake --build build --target guide_4_05_12
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.12-RegisterEventHotKey/Example.mm
