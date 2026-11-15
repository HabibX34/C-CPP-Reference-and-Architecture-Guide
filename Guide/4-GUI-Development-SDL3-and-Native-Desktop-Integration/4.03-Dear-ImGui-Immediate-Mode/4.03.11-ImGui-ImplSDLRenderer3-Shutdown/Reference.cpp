//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.11] ImGui_ImplSDLRenderer3_Shutdown
//! ============================================================================
/// Index category: Backend Frame and Shutdown
/// Header / Library: <backends/imgui_impl_sdlrenderer3.h> · Dear ImGui renderer backend

//! Signature / Prototype
/// void ImGui_ImplSDLRenderer3_Shutdown();

//! Definition and cost
/// Releases backend-specific renderer state and associated resources.

//! Parameters, return value and failure states
/// Call once for a successful init, while the SDL renderer and context remain live.
/// Returns void.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_11
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.11-ImGui-ImplSDLRenderer3-Shutdown/Example.cpp
