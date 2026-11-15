//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! GUI Development SDL3 and Native Desktop Integration
//! ============================================================================
/// Architecture notes and reading order
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! UI Thread and Resource Graph
/// Own window creation, event polling, widget updates and presentation on the platform's UI thread.
/// Workers exchange bounded messages with the UI dispatcher. Give each window a stable identifier
/// and a renderer-specific resource set. A frame consumes immutable state. A resize or DPI event
/// invalidates physical pixel resources even when logical widget dimensions stay the same.
///
/// The SDL3 two-dimensional rendering examples clear, compose and present once per invalidated
/// window. Save persistent content in owned textures or model data and redraw after expose. The
/// ImGui frame polls events, starts both backends, submits widgets, finalizes draw data, composites
/// it over the application surface and presents. Honor capture flags for overlapping application
/// controls. Immediate mode can coexist with application-level dirty scheduling, with animations,
/// input and display changes waking frames.
///

//! Desktop Integration
/// Win32 dispatch handles WM_HOTKEY and the tray callback on the owning thread. On Explorer restart
/// the tray entry needs re-registration. On X11, a passive grab can be refused by the server. On
/// Wayland use the desktop GlobalShortcuts portal where supported and wait for the compositor's
/// asynchronous response. macOS can expose a menu bar command even when global registration fails.
/// A Qt application shortcut remains scoped to the app, and the tray abstraction depends on desktop
/// support. Keep a regular window path available on all three systems.
///
/// SDL3 API reference
/// https://wiki.libsdl.org/SDL3/FrontPage
/// Dear ImGui SDL3 renderer example
/// https://github.com/ocornut/imgui/tree/master/examples/example_sdl3_sdlrenderer3
/// Microsoft Shell notification area API
/// https://learn.microsoft.com/en-us/windows/win32/api/shellapi/nf-shellapi-shell_notifyiconw
/// Qt6 system tray contract
/// https://doc.qt.io/qt-6/qsystemtrayicon.html
/// XDG GlobalShortcuts portal protocol
/// https://flatpak.github.io/xdg-desktop-portal/docs/doc-org.freedesktop.portal.GlobalShortcuts.html
