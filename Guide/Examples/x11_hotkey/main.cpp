//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! X11 passive global key grab
//! ============================================================================
/// Target  Linux · X11 session and Xlib development files
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// Press Ctrl+Alt+G with lock modifiers disabled. The sample releases the grab before exiting.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <iostream>

int last_error{};
int record_error(Display *, XErrorEvent *e) {
    last_error = e->error_code;
    return 0;
}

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
