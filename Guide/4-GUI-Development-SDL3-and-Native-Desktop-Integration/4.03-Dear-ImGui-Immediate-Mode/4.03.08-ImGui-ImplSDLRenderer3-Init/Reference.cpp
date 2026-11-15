//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.08] ImGui_ImplSDLRenderer3_Init
//! ============================================================================
/// Index category: SDL Renderer Backend
/// Header / Library: <backends/imgui_impl_sdlrenderer3.h> · Dear ImGui renderer backend

//! Signature / Prototype
/// bool ImGui_ImplSDLRenderer3_Init(SDL_Renderer* renderer);

//! Definition and cost
/// Registers the SDL_Renderer3 backend for the current context.

//! Parameters, return value and failure states
/// Supply a live SDL renderer and initialized context.
/// Returns bool. On success, later destroy the backend before the renderer.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_08
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.08-ImGui-ImplSDLRenderer3-Init/Example.cpp
