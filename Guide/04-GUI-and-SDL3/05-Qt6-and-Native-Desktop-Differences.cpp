//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05] Qt6 and Native Desktop Differences
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Application and Window

//! ================================================================
//! [4.05.01] QApplication
/// Header / Library  Qt Widgets and Qt Gui · Qt6::Widgets
///
//! Signature / Prototype
/// QApplication(int& argc, char** argv); // documented call form
///
//! Core Definition
/// Owns application-level GUI initialization and the main event loop for widgets. It can consume
/// command-line arguments.
//! Parameters and Return Value
/// Construct once with argc and argv storage that outlives it. Create widgets on the GUI thread.
/// Application exec returns an exit code. Resources must be destroyed in a compatible order.
//# Complete example  Guide/Examples/qt_tray/main.cpp

//! ================================================================
//! [4.05.02] QMainWindow
/// Header / Library  Qt Widgets and Qt Gui · Qt6::Widgets
///
//! Signature / Prototype
/// explicit QMainWindow(QWidget* parent = nullptr, Qt::WindowFlags flags = Qt::WindowFlags());
///
//! Core Definition
/// A top-level widget with central-widget, menu, toolbar and dock infrastructure. Qt parent
/// ownership can manage child widgets.
//! Parameters and Return Value
/// Supply optional parent and flags. Assign a central widget when using the main window layout.
/// Construction creates the C++ widget. Showing it connects native window state as needed.
//# Complete example  Guide/Examples/qt_tray/main.cpp

//! ================================================================
//! [4.05.03] QWindow
/// Header / Library  Qt Widgets and Qt Gui · Qt6::Widgets
///
//! Signature / Prototype
/// explicit QWindow(QScreen* screen = nullptr);
///
//! Core Definition
/// Represents a native-window abstraction below QWidget layout. Creation and surface capabilities
/// depend on the backend.
//! Parameters and Return Value
/// Select an optional screen. Access widget windowHandle only when the backing window exists.
/// Native handle, pixel ratio and exposure can change. Query them at the relevant lifecycle event.
//# Complete example  Guide/Examples/qt_tray/main.cpp

//! Actions and Tray

//! ================================================================
//! [4.05.04] QAction
/// Header / Library  Qt Widgets and Qt Gui · Qt6::Widgets
///
//! Signature / Prototype
/// explicit QAction(const QString& text, QObject* parent = nullptr);
///
//! Core Definition
/// Represents an action reusable in menus, toolbars or shortcuts. Triggered emits the action
/// signal.
//! Parameters and Return Value
/// Pass text and an optional QObject parent. Connect the signal to UI-owned state.
/// The action is valid while its QObject lives. Parent destruction can release it.
//# Complete example  Guide/Examples/qt_tray/main.cpp

//! ================================================================
//! [4.05.05] QShortcut
/// Header / Library  Qt Widgets and Qt Gui · Qt6::Widgets
///
//! Signature / Prototype
/// explicit QShortcut(QObject* parent);
///
//! Core Definition
/// Routes a key sequence within the selected Qt shortcut context. Widget or application scope
/// remains inside the application.
//! Parameters and Return Value
/// Create with a suitable parent, then set the key and context. Handle ambiguous activation when
/// needed.
/// Emits activated or activatedAmbiguously according to the match. Global desktop registration uses
/// a separate native adapter.
//# Complete example  Guide/Examples/qt_tray/main.cpp

//! ================================================================
//! [4.05.06] QSystemTrayIcon
/// Header / Library  Qt Widgets and Qt Gui · Qt6::Widgets
///
//! Signature / Prototype
/// explicit QSystemTrayIcon(const QIcon& icon, QObject* parent = nullptr);
///
//! Core Definition
/// Provides a Qt abstraction for system tray presentation. Backend support depends on the desktop
/// and notification area.
//! Parameters and Return Value
/// Pass a valid icon and optional parent. Check isSystemTrayAvailable and provide a normal window
/// fallback.
/// Tray availability can vary while running. Activation behavior is platform-dependent.
//# Complete example  Guide/Examples/qt_tray/main.cpp

//! Linux Desktop Integration

//! ================================================================
//! [4.05.07] StatusNotifierItem
/// Header / Library  Qt Widgets and Qt Gui · Qt6::Widgets
///
//! Signature / Prototype
/// // D-Bus interface org.kde.StatusNotifierItem, with watcher registration.
///
//! Core Definition
/// Publishes tray item properties and activation methods via desktop D-Bus conventions. A host or
/// watcher is required.
//! Parameters and Return Value
/// Register the item with the watcher or use Qt's tray backend. Keep service and object lifetimes
/// tied to the application.
/// A desktop without a compatible watcher may display no tray icon.
//# Complete example  Guide/Examples/qt_tray/main.cpp

//! ================================================================
//! [4.05.08] XGrabKey
/// Header / Library  <X11/Xlib.h> · -lX11 on an X11 session
///
//! Signature / Prototype
/// int XGrabKey(Display* display, int keycode, unsigned int modifiers, Window grab_window, Bool owner_events, int pointer_mode, int keyboard_mode);
///
//! Core Definition
/// Requests a passive grab that becomes active for the selected key and modifier combination. X
/// server errors can arrive asynchronously.
//! Parameters and Return Value
/// Use the root window for the example and handle BadAccess through an error handler and XSync.
/// Account for lock modifiers in a deployed app.
/// The C return alone does not establish registration. Release matching grabs with XUngrabKey.
//# Complete example  Guide/Examples/x11_hotkey/main.cpp

//! ================================================================
//! [4.05.09] XDG GlobalShortcuts portal
/// Header / Library  org.freedesktop.portal.GlobalShortcuts · session D-Bus
///
//! Signature / Prototype
/// CreateSession(a{sv}) -> o
/// BindShortcuts(o, a(sa{sv}), s, a{sv}) -> o
///
//! Core Definition
/// Negotiates shortcuts through a desktop portal with a session handle and asynchronous
/// Request.Response signals. The compositor decides availability and authorization.
//! Parameters and Return Value
/// Subscribe before issuing requests, use unique tokens, provide shortcut descriptions and handle
/// approval or denial. Listen for Activated on the matching session.
/// Methods return request object paths. Responses and activation arrive asynchronously. Close the
/// session at shutdown.
//# Complete example  Guide/Examples/portal_hotkey/main.cpp

//! macOS Status and Hotkeys

//! ================================================================
//! [4.05.10] NSStatusBar
/// Header / Library  <AppKit/AppKit.h> and <Carbon/Carbon.h> · AppKit and Carbon frameworks
///
//! Signature / Prototype
/// + (NSStatusBar *)systemStatusBar;
///
//! Core Definition
/// Accesses the system status bar where an accessory app can create a status item.
//! Parameters and Return Value
/// Use on the AppKit main thread with an initialized application. Choose a suitable item length.
/// Returns the shared bar object. Retain an owned status item until removal.
//# Complete example  Guide/Examples/mac_tray/main.mm

//! ================================================================
//! [4.05.11] NSStatusItem
/// Header / Library  <AppKit/AppKit.h> and <Carbon/Carbon.h> · AppKit and Carbon frameworks
///
//! Signature / Prototype
/// - (NSStatusItem *)statusItemWithLength:(CGFloat)length; // NSStatusBar method
///
//! Core Definition
/// Represents an item hosted in the macOS menu bar. A menu or button action can provide app
/// commands.
//! Parameters and Return Value
/// Create via NSStatusBar, retain it and configure its button or menu. Remove it during explicit
/// shutdown.
/// Returns the created item. Visibility depends on menu-bar state and platform behavior.
//# Complete example  Guide/Examples/mac_tray/main.mm

//! ================================================================
//! [4.05.12] RegisterEventHotKey
/// Header / Library  <AppKit/AppKit.h> and <Carbon/Carbon.h> · AppKit and Carbon frameworks
///
//! Signature / Prototype
/// OSStatus RegisterEventHotKey(UInt32 keyCode, UInt32 modifiers, EventHotKeyID id, EventTargetRef target, OptionBits options, EventHotKeyRef* outRef);
///
//! Core Definition
/// Registers a Carbon hotkey that delivers an event to the supplied event target. The OS can reject
/// reserved or already registered combinations.
//! Parameters and Return Value
/// Supply hardware virtual key, modifier mask, stable identifier and target. Install a matching
/// event handler.
/// Returns OSStatus and a reference on success. Report registration failure through the
/// application's UI.
//# Complete example  Guide/Examples/mac_tray/main.mm

//! ================================================================
//! [4.05.13] UnregisterEventHotKey
/// Header / Library  <AppKit/AppKit.h> and <Carbon/Carbon.h> · AppKit and Carbon frameworks
///
//! Signature / Prototype
/// OSStatus UnregisterEventHotKey(EventHotKeyRef hotKey);
///
//! Core Definition
/// Releases a Carbon hotkey registration.
//! Parameters and Return Value
/// Pass the live reference from successful registration. Remove handlers after unregistering.
/// Returns OSStatus. Treat the reference as released on successful unregister.
//# Complete example  Guide/Examples/mac_tray/main.mm

//! Portability Boundaries

//! ================================================================
//! [4.05.14] TrayAdapter
/// Header / Library  main.cpp · guide desktop adapter contracts
///
//! Signature / Prototype
/// struct TrayAdapter;
///
//! Core Definition
/// Separates app commands and tray availability from platform-specific icon presentation.
//! Parameters and Return Value
/// Initialize on the UI thread. Expose a regular-window fallback if tray registration fails.
/// Returns explicit availability. Commands can still be delivered without a tray.
//# Complete example  Guide/Examples/desktop_ports/main.cpp

//! ================================================================
//! [4.05.15] GlobalShortcutAdapter
/// Header / Library  main.cpp · guide desktop adapter contracts
///
//! Signature / Prototype
/// struct GlobalShortcutAdapter;
///
//! Core Definition
/// Normalizes registered, denied and unsupported results while preserving platform-specific
/// permission handling.
//! Parameters and Return Value
/// Register a stable app action and route activations to the UI dispatcher. Release on shutdown.
/// Returns a structured state. A denied hotkey does not prevent normal controls from working.
//# Complete example  Guide/Examples/desktop_ports/main.cpp

//! ================================================================
//! [4.05.16] UiIntegrationTests
/// Header / Library  main.cpp · guide desktop adapter contracts
///
//! Signature / Prototype
/// struct UiIntegrationTests;
///
//! Core Definition
/// Checks the application state transitions with fake adapters before native smoke tests.
//! Parameters and Return Value
/// Exercise unavailable tray, denied shortcut and normal command activation. Run real platform
/// sessions separately.
/// Returns a pass/fail result. Fake adapters cannot establish OS registration or compositor
/// support.
//# Complete example  Guide/Examples/desktop_ports/main.cpp
