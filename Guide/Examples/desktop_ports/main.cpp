//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Tray and shortcut fallback contract test
//! ============================================================================
/// Target  Windows, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The normal window stays available when the tray and hotkey are unavailable, then activation
/// reaches the application state.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <functional>
#include <utility>

enum class HotkeyState { registered, denied, unsupported };
struct TrayAdapter {
    virtual bool install(std::function<void()> on_click) = 0;
    virtual ~TrayAdapter() = default;
};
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
int main() {
    return UiIntegrationTests::run() ? 0 : 1;
}
