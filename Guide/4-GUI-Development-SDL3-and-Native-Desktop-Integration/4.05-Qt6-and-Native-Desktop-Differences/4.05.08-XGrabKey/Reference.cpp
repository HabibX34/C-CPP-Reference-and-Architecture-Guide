//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.08] XGrabKey
//! ============================================================================
/// Index category: Linux Desktop Integration
/// Header / Library: <X11/Xlib.h> · -lX11 on an X11 session

//! Signature / Prototype
/// int XGrabKey(Display* display, int keycode, unsigned int modifiers, Window grab_window, Bool owner_events, int pointer_mode, int keyboard_mode);

//! Definition and cost
/// Requests a passive grab that becomes active for the selected key and modifier combination. X
/// server errors can arrive asynchronously.

//! Parameters, return value and failure states
/// Use the root window for the example and handle BadAccess through an error handler and XSync.
/// Account for lock modifiers in a deployed app.
/// The C return alone does not establish registration. Release matching grabs with XUngrabKey.

//! Platform and build
/// Linux · X11 session and Xlib development files
/// From the repository root: cmake --build build --target guide_4_05_08
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.08-XGrabKey/Example.cpp
