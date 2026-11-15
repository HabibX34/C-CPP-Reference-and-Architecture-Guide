//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.03] ImGui::Render
//! ============================================================================
/// Index category: Context and Frame
/// Header / Library: <imgui.h> · Dear ImGui core

//! Signature / Prototype
/// void Render();

//! Definition and cost
/// Finalizes the ImGui frame and makes draw data available. The renderer backend converts this
/// draw data into graphics work.

//! Parameters, return value and failure states
/// Call after balancing UI begin/end operations. Render the resulting data before the next frame
/// invalidates it.
/// Returns void. Retrieve the per-frame data with GetDrawData.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_03
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.03-ImGui-Render/Example.cpp
