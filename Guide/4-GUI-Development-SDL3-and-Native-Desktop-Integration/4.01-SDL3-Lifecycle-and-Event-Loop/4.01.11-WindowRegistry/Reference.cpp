//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.11] WindowRegistry
//! ============================================================================
/// Index category: UI State and DPI
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// class WindowRegistry;

//! Definition and cost
/// Tracks live windows by SDL_WindowID and ties renderer state to window ownership. Events locate
/// a live target by ID.

//! Parameters, return value and failure states
/// Insert initialized window state and erase it on close. Treat events for unknown IDs as stale.
/// Lookup can miss normally. Destruction releases each owned renderer before its window.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_11
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.11-WindowRegistry/Example.cpp
