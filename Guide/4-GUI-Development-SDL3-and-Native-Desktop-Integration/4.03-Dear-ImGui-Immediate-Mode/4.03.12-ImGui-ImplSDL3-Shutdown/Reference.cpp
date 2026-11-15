//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.12] ImGui_ImplSDL3_Shutdown
//! ============================================================================
/// Index category: Backend Frame and Shutdown
/// Header / Library: <backends/imgui_impl_sdl3.h> · Dear ImGui SDL3 backend

//! Signature / Prototype
/// void ImGui_ImplSDL3_Shutdown();

//! Definition and cost
/// Releases platform backend state.

//! Parameters, return value and failure states
/// Shut down after the final frame and before destroying the SDL window or context.
/// Returns void.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_12
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.12-ImGui-ImplSDL3-Shutdown/Example.cpp
