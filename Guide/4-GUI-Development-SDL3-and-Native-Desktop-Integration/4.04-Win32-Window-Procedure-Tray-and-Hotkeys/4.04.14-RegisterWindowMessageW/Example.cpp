//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.04.14] RegisterWindowMessageW — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: WndProc handles messages on the UI thread. Keep the tray icon data and its owner
/// window alive, handle taskbar recreation, and remove the icon and hotkey before window
/// teardown. GetMessageW has error, quit and message states.
/// Expected result: Ctrl+Alt+G or tray activation toggles the window. Restart Explorer to
/// exercise icon re-registration.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/win_tray/main.cpp
/// Platform: Windows · Explorer desktop session
/// Build target: guide_4_04_14

#define NOMINMAX
#include <cwchar>
#include <iostream>
#include <shellapi.h>
#include <windows.h>

constexpr UINT tray_message = WM_APP + 1;
constexpr UINT icon_id = 1;
constexpr int hotkey = 17;
struct State {
    UINT explorer_restart{};
    bool tray{}, registered{};
};
/// [4.04.12] NOTIFYICONDATAW: Describes a notification-area icon, identity, callback message and
/// supported content fields. The cbSize field identifies structure size.
NOTIFYICONDATAW icon(HWND hwnd) {
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof data;
    data.hWnd = hwnd;
    data.uID = icon_id;
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    data.uCallbackMessage = tray_message;
    data.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcscpy_s(data.szTip, L"C++ desktop reference");
    return data;
}
bool install_icon(HWND hwnd) {
    auto data = icon(hwnd);
    /// [4.04.13] Shell_NotifyIconW: Adds, modifies, deletes or configures a shell notification-area
    /// icon. Explorer restart can require re-registration.
    if (!Shell_NotifyIconW(NIM_ADD, &data))
        return false;
    data.uVersion = NOTIFYICON_VERSION_4;
    if (Shell_NotifyIconW(NIM_SETVERSION, &data))
        return true;
    Shell_NotifyIconW(NIM_DELETE, &data);
    return false;
}
void toggle(HWND hwnd) {
    if (IsWindowVisible(hwnd))
        ShowWindow(hwnd, SW_HIDE);
    else {
        ShowWindow(hwnd, SW_RESTORE);
        SetForegroundWindow(hwnd);
    }
}
/// [4.04.03] WndProc: Dispatches native window messages for the example. Callback arguments are
/// message-specific and have pointer-sized types.
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        const auto *create = reinterpret_cast<const CREATESTRUCTW *>(lp);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        return TRUE;
    }
    auto *state = reinterpret_cast<State *>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (!state)
        /// [4.04.04] DefWindowProcW: Applies default behavior for unhandled window messages.
        return DefWindowProcW(hwnd, msg, wp, lp);
    if (msg == state->explorer_restart) {
        state->tray = install_icon(hwnd);
        if (!state->tray)
            ShowWindow(hwnd, SW_SHOW);
        return 0;
    }
    switch (msg) {
    /// [4.04.11] WM_HOTKEY: Notifies the application that a registered hotkey was activated. lParam
    /// packs modifiers and the virtual-key code.
    case WM_HOTKEY:
        if (wp == hotkey) {
            toggle(hwnd);
            return 0;
        }
        break;
    case tray_message:
        if (HIWORD(lp) == icon_id && (LOWORD(lp) == NIN_SELECT || LOWORD(lp) == NIN_KEYSELECT ||
                                      LOWORD(lp) == WM_CONTEXTMENU))
            toggle(hwnd);
        return 0;
    case WM_DESTROY:
        if (state->registered)
            /// [4.04.10] UnregisterHotKey: Removes the hotkey registration for that window or thread.
            UnregisterHotKey(hwnd, hotkey);
        if (state->tray) {
            auto data = icon(hwnd);
            Shell_NotifyIconW(NIM_DELETE, &data);
        }
        /// [4.04.08] PostQuitMessage: Posts WM_QUIT for the current thread's message loop. This is a loop
        /// termination signal.
        PostQuitMessage(0);
        return 0;
    case WM_NCDESTROY:
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const HINSTANCE instance = GetModuleHandleW(nullptr);
    const wchar_t *name = L"CCRefWindow";
    WNDCLASSEXW cls{};
    cls.cbSize = sizeof cls;
    cls.hInstance = instance;
    cls.lpszClassName = name;
    cls.lpfnWndProc = WndProc;
    cls.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    cls.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    /// [4.04.01] RegisterClassExW: Registers a named wide window class and associates its window
    /// procedure.
    if (!RegisterClassExW(&cls))
        return 1;
    State state;
    //# [4.04.14] RegisterWindowMessageW: Obtains a system-wide registered message identifier for the
    //# supplied name.
    state.explorer_restart = RegisterWindowMessageW(L"TaskbarCreated");
    if (!state.explorer_restart)
        return 1;
    HWND window =
        /// [4.04.02] CreateWindowExW: Creates a native window and can invoke its callback before
        /// returning. Application state can be passed through the creation data.
        CreateWindowExW(0, name, L"Reference tray and hotkey", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT,
                        CW_USEDEFAULT, 640, 420, nullptr, nullptr, instance, &state);
    if (!window)
        return 1;
    state.tray = install_icon(window);
    state.registered =
        /// [4.04.09] RegisterHotKey: Registers a system hotkey associated with a window or thread. The OS
        /// routes matching input as WM_HOTKEY.
        RegisterHotKey(window, hotkey, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'G') != 0;
    if (!state.registered)
        std::cerr << "Ctrl+Alt+G unavailable\n";
    ShowWindow(window, SW_SHOW);
    MSG message{};
    for (;;) {
        /// [4.04.05] GetMessageW: Gets the next message from the thread queue and can block. The result
        /// has three meanings despite its BOOL type.
        const auto status = GetMessageW(&message, nullptr, 0, 0);
        if (status < 0) {
            DestroyWindow(window);
            return 1;
        }
        if (status == 0)
            return static_cast<int>(message.wParam);
        /// [4.04.06] TranslateMessage: Translates eligible key messages into character messages posted to
        /// the queue. It leaves the original message available to dispatch.
        TranslateMessage(&message);
        /// [4.04.07] DispatchMessageW: Routes a queued message to its window callback or supported timer
        /// callback.
        DispatchMessageW(&message);
    }
}
