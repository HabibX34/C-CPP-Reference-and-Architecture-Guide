//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.06] ImGui_ImplSDL3_ProcessEvent
//! ============================================================================
/// Index category: SDL3 Input Backend
/// Header / Library: <backends/imgui_impl_sdl3.h> · Dear ImGui SDL3 backend

//! Signature / Prototype
/// bool ImGui_ImplSDL3_ProcessEvent(const SDL_Event* event);

//! Definition and cost
/// Feeds one SDL event into the Dear ImGui platform backend. The app still owns event dispatch
/// and global lifecycle handling.

//! Parameters, return value and failure states
/// Pass each received event. Use ImGui IO capture flags to arbitrate application input.
/// Returns whether the backend recognized the event. Recognition alone does not replace capture
/// policy.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_06
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.06-ImGui-ImplSDL3-ProcessEvent/Example.cpp
