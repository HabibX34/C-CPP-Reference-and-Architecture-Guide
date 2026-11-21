//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.01] ImGui::CreateContext
//! ============================================================================
/// Index category: Context and Frame
/// Header / Library: <imgui.h> · Dear ImGui core

//! Signature / Prototype
/// ImGuiContext* CreateContext(ImFontAtlas* shared_font_atlas = NULL);

//! Definition and cost
/// Creates and selects a Dear ImGui context holding UI state and optional shared fonts.

//! Parameters, return value and failure states
/// Pass null for an owned font atlas or keep the shared atlas alive across contexts.
/// Returns a context. Shut down backends before destroying it.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_01
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.01-ImGui-CreateContext/Example.cpp
