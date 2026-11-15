//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.10] UiDispatcher
//! ============================================================================
/// Index category: UI State and DPI
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// class UiDispatcher;

//! Definition and cost
/// Queues bounded work for the UI thread and pushes a user event to wake the loop. The fallback
/// timeout ensures a dropped wake does not strand queued work.

//! Parameters, return value and failure states
/// Submit small callable tasks and avoid capturing dead UI objects. Drain only on the UI thread.
/// Post returns false when full. Exceptions from dispatched code follow the UI failure policy.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_10
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.10-UiDispatcher/Example.cpp
