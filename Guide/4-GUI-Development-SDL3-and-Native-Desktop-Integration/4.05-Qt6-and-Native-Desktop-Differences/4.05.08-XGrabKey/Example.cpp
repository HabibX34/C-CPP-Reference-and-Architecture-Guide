//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.08] XGrabKey — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Press Ctrl+Alt+G with lock modifiers disabled. The sample releases the grab before
/// exiting.
/// Expected result: Press Ctrl+Alt+G with lock modifiers disabled. The sample releases the grab
/// before exiting.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/x11_hotkey/main.cpp
/// Platform: Linux · X11 session and Xlib development files
/// Build target: guide_4_05_08

#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <iostream>

int last_error{};
int record_error(Display *, XErrorEvent *e) {
    last_error = e->error_code;
    return 0;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    Display *display = XOpenDisplay(nullptr);
    if (!display) {
        std::cerr << "An X11 session is required\n";
        return 2;
    }
    const auto root = DefaultRootWindow(display);
    const int code = XKeysymToKeycode(display, XK_G);
    constexpr unsigned modifiers = ControlMask | Mod1Mask;
    if (!code) {
        XCloseDisplay(display);
        return 1;
    }
    XSync(display, False);
    const auto previous = XSetErrorHandler(record_error);
    //# [4.05.08] XGrabKey: Requests a passive grab that becomes active for the selected key and
    //# modifier combination. X server errors can arrive asynchronously.
    XGrabKey(display, code, modifiers, root, False, GrabModeAsync, GrabModeAsync);
    XSync(display, False);
    XSetErrorHandler(previous);
    if (last_error) {
        XCloseDisplay(display);
        return 1;
    }
    std::cout << "Press Ctrl+Alt+G with Caps Lock and Num Lock off\n";
    for (;;) {
        XEvent e;
        XNextEvent(display, &e);
        if (e.type == KeyPress && e.xkey.keycode == static_cast<unsigned>(code))
            break;
    }
    XUngrabKey(display, code, modifiers, root);
    XCloseDisplay(display);
    return 0;
}
