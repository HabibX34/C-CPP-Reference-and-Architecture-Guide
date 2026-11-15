//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.15] ImGui::GetDrawData
//! ============================================================================
/// Index category: Overlay Composition
/// Header / Library: <imgui.h> · Dear ImGui core and guide overlay

//! Signature / Prototype
/// ImDrawData* GetDrawData();

//! Definition and cost
/// Returns current frame draw lists for a renderer backend.

//! Parameters, return value and failure states
/// Call after Render and before starting the next frame. Borrow the data.
/// Returns a pointer for the finalized frame, with validity determined by frame lifecycle.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_15
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.15-ImGui-GetDrawData/Example.cpp
