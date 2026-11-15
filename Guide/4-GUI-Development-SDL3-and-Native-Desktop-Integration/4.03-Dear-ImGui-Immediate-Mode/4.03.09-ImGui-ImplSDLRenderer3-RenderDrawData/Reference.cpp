//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.09] ImGui_ImplSDLRenderer3_RenderDrawData
//! ============================================================================
/// Index category: SDL Renderer Backend
/// Header / Library: <backends/imgui_impl_sdlrenderer3.h> · Dear ImGui renderer backend

//! Signature / Prototype
/// void ImGui_ImplSDLRenderer3_RenderDrawData(ImDrawData* draw_data, SDL_Renderer* renderer);

//! Definition and cost
/// Submits ImGui's clip rectangles, textures and geometry through SDL's renderer.

//! Parameters, return value and failure states
/// Pass the current frame's draw data and matching SDL renderer. Compose after base drawing when
/// the GUI is an overlay.
/// Returns void. Present through SDL after the overlay call.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_09
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.09-ImGui-ImplSDLRenderer3-RenderDrawData/Example.cpp
