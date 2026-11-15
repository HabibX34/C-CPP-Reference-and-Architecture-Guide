//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04] Win32 Window Procedure, Tray and Hotkeys
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Window Class and Creation

//! ================================================================
//! [4.04.01] RegisterClassExW
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// ATOM WINAPI RegisterClassExW(const WNDCLASSEXW* lpwcx);
///
//! Core Definition
/// Registers a named wide window class and associates its window procedure.
//! Parameters and Return Value
/// Fill cbSize, module instance, class name, cursor and callback as needed.
/// Returns a nonzero atom or zero on failure.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.02] CreateWindowExW
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// HWND WINAPI CreateWindowExW(DWORD exStyle, LPCWSTR className, LPCWSTR name, DWORD style, int x, int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID param);
///
//! Core Definition
/// Creates a native window and can invoke its callback before returning. Application state can be
/// passed through the creation data.
//! Parameters and Return Value
/// Provide a registered class and valid instance. In WM_NCCREATE, install state before later
/// messages use it.
/// Returns HWND or null. Destroy a successful window through DestroyWindow.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.03] WndProc
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// LRESULT CALLBACK WndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
///
//! Core Definition
/// Dispatches native window messages for the example. Callback arguments are message-specific and
/// have pointer-sized types.
//! Parameters and Return Value
/// Decode parameters according to the message. Contain exceptions at the callback boundary.
/// Return the documented LRESULT for handled cases and delegate others.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.04] DefWindowProcW
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// LRESULT WINAPI DefWindowProcW(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
///
//! Core Definition
/// Applies default behavior for unhandled window messages.
//! Parameters and Return Value
/// Pass the original window and message arguments when not providing custom behavior.
/// Returns the message-specific result.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! Message Dispatch

//! ================================================================
//! [4.04.05] GetMessageW
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// BOOL WINAPI GetMessageW(LPMSG lpMsg, HWND hWnd, UINT min, UINT max);
///
//! Core Definition
/// Gets the next message from the thread queue and can block. The result has three meanings despite
/// its BOOL type.
//! Parameters and Return Value
/// Pass writable MSG storage and an intentional filter, commonly null and zero bounds.
/// Positive means a message, zero means WM_QUIT, and -1 means error.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.06] TranslateMessage
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// BOOL WINAPI TranslateMessage(const MSG* lpMsg);
///
//! Core Definition
/// Translates eligible key messages into character messages posted to the queue. It leaves the
/// original message available to dispatch.
//! Parameters and Return Value
/// Pass the retrieved MSG. Account for accelerator or dialog handling first when present.
/// Returns BOOL with the documented key-message behavior.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.07] DispatchMessageW
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// LRESULT WINAPI DispatchMessageW(const MSG* lpMsg);
///
//! Core Definition
/// Routes a queued message to its window callback or supported timer callback.
//! Parameters and Return Value
/// Pass a retrieved MSG. Keep window-owned state valid through callback execution.
/// Returns the callback result as applicable.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.08] PostQuitMessage
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// VOID WINAPI PostQuitMessage(int nExitCode);
///
//! Core Definition
/// Posts WM_QUIT for the current thread's message loop. This is a loop termination signal.
//! Parameters and Return Value
/// Pass the intended process exit code after the UI shutdown condition is reached.
/// Returns void. GetMessageW later returns zero and exposes the code in wParam.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! Global Hotkey Lifecycle

//! ================================================================
//! [4.04.09] RegisterHotKey
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// BOOL WINAPI RegisterHotKey(HWND hWnd, int id, UINT fsModifiers, UINT vk);
///
//! Core Definition
/// Registers a system hotkey associated with a window or thread. The OS routes matching input as
/// WM_HOTKEY.
//! Parameters and Return Value
/// Supply a unique application ID, modifiers and virtual-key code. Handle collisions and reserved
/// combinations.
/// Returns BOOL. Unregister the same window and ID when finished.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.10] UnregisterHotKey
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// BOOL WINAPI UnregisterHotKey(HWND hWnd, int id);
///
//! Core Definition
/// Removes the hotkey registration for that window or thread.
//! Parameters and Return Value
/// Supply the same HWND and ID used when registering. Release it before destroying its state.
/// Returns BOOL.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.11] WM_HOTKEY
/// Header / Library  <windows.h> · User32.lib
///
//! Signature / Prototype
/// // Window message identifier. wParam is the hotkey ID.
///
//! Core Definition
/// Notifies the application that a registered hotkey was activated. lParam packs modifiers and the
/// virtual-key code.
//! Parameters and Return Value
/// Check wParam before dispatching the application action. Keep UI actions on the owning thread.
/// Return a handled message result. Avoid expensive work inside WndProc.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! Notification Area

//! ================================================================
//! [4.04.12] NOTIFYICONDATAW
/// Header / Library  <shellapi.h>, <windows.h> · Shell32.lib and User32.lib
///
//! Signature / Prototype
/// typedef struct _NOTIFYICONDATAW NOTIFYICONDATAW;
///
//! Core Definition
/// Describes a notification-area icon, identity, callback message and supported content fields. The
/// cbSize field identifies structure size.
//! Parameters and Return Value
/// Initialize the structure, use a stable window/ID or GUID and set the matching uFlags.
/// Used by Shell_NotifyIconW. A version change is requested with a separate call.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.13] Shell_NotifyIconW
/// Header / Library  <shellapi.h>, <windows.h> · Shell32.lib and User32.lib
///
//! Signature / Prototype
/// BOOL WINAPI Shell_NotifyIconW(DWORD dwMessage, PNOTIFYICONDATAW lpData);
///
//! Core Definition
/// Adds, modifies, deletes or configures a shell notification-area icon. Explorer restart can
/// require re-registration.
//! Parameters and Return Value
/// Pass a supported NIM operation and matching populated data. Call NIM_SETVERSION after a
/// successful add.
/// Returns BOOL. Application state must tolerate icon registration failure.
//# Complete example  Guide/Examples/win_tray/main.cpp

//! ================================================================
//! [4.04.14] RegisterWindowMessageW
/// Header / Library  <shellapi.h>, <windows.h> · Shell32.lib and User32.lib
///
//! Signature / Prototype
/// UINT WINAPI RegisterWindowMessageW(LPCWSTR lpString);
///
//! Core Definition
/// Obtains a system-wide registered message identifier for the supplied name.
//! Parameters and Return Value
/// Pass the named message, such as TaskbarCreated for shell restart handling.
/// Returns the message identifier or zero on failure.
//# Complete example  Guide/Examples/win_tray/main.cpp
