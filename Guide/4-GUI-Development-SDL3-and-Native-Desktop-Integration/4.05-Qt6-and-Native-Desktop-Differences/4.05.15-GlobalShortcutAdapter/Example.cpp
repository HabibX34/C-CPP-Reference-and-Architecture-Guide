//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.15] GlobalShortcutAdapter — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: The normal window stays available when the tray and hotkey are unavailable, then
/// activation reaches the application state.
/// Expected result: The normal window stays available when the tray and hotkey are unavailable,
/// then activation reaches the application state.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/desktop_ports/main.cpp
/// Platform: Windows, Linux and macOS
/// Build target: guide_4_05_15

#include <functional>
#include <utility>

enum class HotkeyState { registered, denied, unsupported };
/// [4.05.14] TrayAdapter: Separates app commands and tray availability from platform-specific
/// icon presentation.
struct TrayAdapter {
    virtual bool install(std::function<void()> on_click) = 0;
    virtual ~TrayAdapter() = default;
};
//# [4.05.15] GlobalShortcutAdapter: Normalizes registered, denied and unsupported results while
//# preserving platform-specific permission handling.
struct GlobalShortcutAdapter {
    virtual HotkeyState bind(std::function<void()> on_activate) = 0;
    virtual ~GlobalShortcutAdapter() = default;
};
struct DesktopState {
    bool show_window = false;
    int commands = 0;
    HotkeyState shortcut{};
    void init(TrayAdapter &tray, GlobalShortcutAdapter &hotkey) {
        if (!tray.install([this] { ++commands; }))
            show_window = true;
        shortcut = hotkey.bind([this] { ++commands; });
    }
};
/// [4.05.16] UiIntegrationTests: Checks the application state transitions with fake adapters
/// before native smoke tests.
struct UiIntegrationTests {
    struct Tray final : TrayAdapter {
        bool install(std::function<void()>) override {
            return false;
        }
    };
    struct Hotkey final : GlobalShortcutAdapter {
        HotkeyState state = HotkeyState::denied;
        std::function<void()> action;
        HotkeyState bind(std::function<void()> call) override {
            if (state == HotkeyState::registered)
                /// std::move permits ownership transfer; the receiving operation performs the move.
                action = std::move(call);
            return state;
        }
    };
    static bool run() {
        DesktopState app;
        Tray tray;
        Hotkey hotkey;
        app.init(tray, hotkey);
        if (!app.show_window || app.shortcut != HotkeyState::denied || hotkey.action)
            return false;
        hotkey.state = HotkeyState::registered;
        app.init(tray, hotkey);
        hotkey.action();
        return app.commands == 1;
    }
};
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    return UiIntegrationTests::run() ? 0 : 1;
}
