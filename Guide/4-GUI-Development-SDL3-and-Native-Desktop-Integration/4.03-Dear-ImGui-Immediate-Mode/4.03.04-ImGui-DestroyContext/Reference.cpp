//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.04] ImGui::DestroyContext
//! ============================================================================
/// Index category: Context and Frame
/// Header / Library: <imgui.h> · Dear ImGui core

//! Signature / Prototype
/// void DestroyContext(ImGuiContext* ctx = NULL);

//! Definition and cost
/// Destroys a context and its owned UI state. A null argument selects the current context.

//! Parameters, return value and failure states
/// Shut down the matching input and renderer backends first. Pass the intended context explicitly
/// when managing multiple contexts.
/// Returns void. References into the old context become invalid.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_04
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.04-ImGui-DestroyContext/Example.cpp
