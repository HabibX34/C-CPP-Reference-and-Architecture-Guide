//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.05] ImGui_ImplSDL3_InitForSDLRenderer
//! ============================================================================
/// Index category: SDL3 Input Backend
/// Header / Library: <backends/imgui_impl_sdl3.h> · Dear ImGui SDL3 backend

//! Signature / Prototype
/// bool ImGui_ImplSDL3_InitForSDLRenderer(SDL_Window* window, SDL_Renderer* renderer);

//! Definition and cost
/// Installs the SDL3 platform backend configured for SDL_Renderer. It stores platform input and
/// timing state.

//! Parameters, return value and failure states
/// Pass initialized SDL window and renderer after creating the ImGui context.
/// Returns bool. Call backend shutdown for a successful initialization.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_05
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.05-ImGui-ImplSDL3-InitForSDLRenderer/Example.cpp
