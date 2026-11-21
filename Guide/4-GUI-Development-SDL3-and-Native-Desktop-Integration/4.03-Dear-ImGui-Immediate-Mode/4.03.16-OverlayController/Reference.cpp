//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.16] OverlayController
//! ============================================================================
/// Index category: Overlay Composition
/// Header / Library: <imgui.h> · Dear ImGui core and guide overlay

//! Signature / Prototype
/// struct OverlayController;

//! Definition and cost
/// Tracks visibility and submits immediate-mode widgets between frame boundaries. UI capture and
/// application commands are explicit.

//! Parameters, return value and failure states
/// Feed a hotkey or application command into toggle. Use main-thread state for widget
/// construction.
/// Draw updates the overlay's open state and emits widgets when visible.

//! Platform and build
/// Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// From the repository root: cmake --build build --target guide_4_03_16
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.03-Dear-ImGui-Immediate-Mode/4.03.16-OverlayController/Example.cpp
