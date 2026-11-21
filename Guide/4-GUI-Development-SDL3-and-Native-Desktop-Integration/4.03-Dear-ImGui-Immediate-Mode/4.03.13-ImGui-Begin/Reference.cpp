//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.13] ImGui::Begin
//! ============================================================================
/// Index category: Overlay Composition
/// Header / Library: <imgui.h> · Dear ImGui core and guide overlay

//! Signature / Prototype
/// bool Begin(const char* name, bool* p_open = NULL, ImGuiWindowFlags flags = 0);

//! Definition and cost
/// Begins submitting an ImGui window. The return indicates whether its contents should be
/// submitted for this frame.

//! Parameters, return value and failure states
/// Supply a stable ID-bearing name, optional open state and window flags. Always pair Begin with
/// End.
/// Returns false for cases such as a collapsed window. End is still required.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_13
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.13-ImGui-Begin/Example.cpp
