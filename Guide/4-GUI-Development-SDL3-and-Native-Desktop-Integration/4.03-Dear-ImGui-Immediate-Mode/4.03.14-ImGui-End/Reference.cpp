//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.14] ImGui::End
//! ============================================================================
/// Index category: Overlay Composition
/// Header / Library: <imgui.h> · Dear ImGui core and guide overlay

//! Signature / Prototype
/// void End();

//! Definition and cost
/// Closes the current window submission scope.

//! Parameters, return value and failure states
/// Call once for every Begin on all branches.
/// Returns void. Unbalanced scopes violate frame invariants.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_14
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.14-ImGui-End/Example.cpp
