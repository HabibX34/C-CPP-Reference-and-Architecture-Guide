//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.10] ImGui_ImplSDLRenderer3_NewFrame
//! ============================================================================
/// Index category: Backend Frame and Shutdown
/// Header / Library: <backends/imgui_impl_sdlrenderer3.h> · Dear ImGui renderer backend

//! Signature / Prototype
/// void ImGui_ImplSDLRenderer3_NewFrame();

//! Definition and cost
/// Performs per-frame setup for the renderer backend.

//! Parameters, return value and failure states
/// Call before ImGui::NewFrame with the backend and its renderer alive.
/// Returns void.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_10
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.10-ImGui-ImplSDLRenderer3-NewFrame/Example.cpp
