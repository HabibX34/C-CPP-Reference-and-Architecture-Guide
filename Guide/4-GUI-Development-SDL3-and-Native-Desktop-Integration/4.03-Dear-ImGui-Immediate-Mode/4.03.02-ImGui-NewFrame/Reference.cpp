//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.02] ImGui::NewFrame
//! ============================================================================
/// Index category: Context and Frame
/// Header / Library: <imgui.h> · Dear ImGui core

//! Signature / Prototype
/// void NewFrame();

//! Definition and cost
/// Starts a new immediate-mode frame after input/backend updates. Widgets called later describe
/// that frame.

//! Parameters, return value and failure states
/// Update the renderer and platform backends first. Call UI code on the owning context thread.
/// Returns void. End the frame through Render or the documented frame termination path.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_02
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.02-ImGui-NewFrame/Example.cpp
