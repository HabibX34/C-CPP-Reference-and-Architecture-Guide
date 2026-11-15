//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.07] SDL_PollEvent
//! ============================================================================
/// Index category: Events and Idle Waiting
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_PollEvent(SDL_Event* event);

//! Definition and cost
/// Retrieves a queued event without waiting, pumping on the main thread as appropriate.

//! Parameters, return value and failure states
/// Pass SDL_Event storage to consume the next event. Dispatch by type and window ID.
/// Returns true when an event is available, false when none is pending.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_07
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.07-SDL-PollEvent/Example.cpp
