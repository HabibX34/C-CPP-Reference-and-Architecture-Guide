//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Win32 message loop tray and global hotkey
//! ============================================================================
/// Target  Windows · Explorer desktop session
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// Ctrl+Alt+G or tray activation toggles the window. Restart Explorer to exercise icon
/// re-registration.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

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
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        const auto *create = reinterpret_cast<const CREATESTRUCTW *>(lp);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        return TRUE;
    }
    auto *state = reinterpret_cast<State *>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (!state)
        return DefWindowProcW(hwnd, msg, wp, lp);
    if (msg == state->explorer_restart) {
        state->tray = install_icon(hwnd);
        if (!state->tray)
            ShowWindow(hwnd, SW_SHOW);
        return 0;
    }
    switch (msg) {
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
            UnregisterHotKey(hwnd, hotkey);
        if (state->tray) {
            auto data = icon(hwnd);
            Shell_NotifyIconW(NIM_DELETE, &data);
        }
        PostQuitMessage(0);
        return 0;
    case WM_NCDESTROY:
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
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
    if (!RegisterClassExW(&cls))
        return 1;
    State state;
    state.explorer_restart = RegisterWindowMessageW(L"TaskbarCreated");
    if (!state.explorer_restart)
        return 1;
    HWND window =
        CreateWindowExW(0, name, L"Reference tray and hotkey", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT,
                        CW_USEDEFAULT, 640, 420, nullptr, nullptr, instance, &state);
    if (!window)
        return 1;
    state.tray = install_icon(window);
    state.registered =
        RegisterHotKey(window, hotkey, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'G') != 0;
    if (!state.registered)
        std::cerr << "Ctrl+Alt+G unavailable\n";
    ShowWindow(window, SW_SHOW);
    MSG message{};
    for (;;) {
        const auto status = GetMessageW(&message, nullptr, 0, 0);
        if (status < 0) {
            DestroyWindow(window);
            return 1;
        }
        if (status == 0)
            return static_cast<int>(message.wParam);
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}
