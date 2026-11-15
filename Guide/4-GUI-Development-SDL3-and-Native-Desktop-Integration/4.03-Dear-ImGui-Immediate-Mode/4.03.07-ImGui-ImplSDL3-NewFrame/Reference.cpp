//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.07] ImGui_ImplSDL3_NewFrame
//! ============================================================================
/// Index category: SDL3 Input Backend
/// Header / Library: <backends/imgui_impl_sdl3.h> · Dear ImGui SDL3 backend

//! Signature / Prototype
/// void ImGui_ImplSDL3_NewFrame();

//! Definition and cost
/// Updates platform IO and timing for a frame.

//! Parameters, return value and failure states
/// Call once per frame before ImGui::NewFrame after polling input.
/// Returns void.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_07
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.07-ImGui-ImplSDL3-NewFrame/Example.cpp
