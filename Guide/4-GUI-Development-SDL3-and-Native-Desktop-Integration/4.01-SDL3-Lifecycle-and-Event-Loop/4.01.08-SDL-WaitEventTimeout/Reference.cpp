//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.08] SDL_WaitEventTimeout
//! ============================================================================
/// Index category: Events and Idle Waiting
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// bool SDL_WaitEventTimeout(SDL_Event* event, Sint32 timeoutMS);

//! Definition and cost
/// Waits for an event up to a millisecond timeout. This supports an idle loop that avoids busy
/// polling.

//! Parameters, return value and failure states
/// Pass event storage and the timeout. Dispatch the returned event before draining the remaining
/// queue.
/// Returns true on an event. False can represent timeout or error. A timeout is normal in the
/// example.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_08
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.08-SDL-WaitEventTimeout/Example.cpp
