//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.09] SDL_Event
//! ============================================================================
/// Index category: Events and Idle Waiting
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// typedef union SDL_Event SDL_Event;

//! Definition and cost
/// A tagged union with a common event type field and type-specific payload. Event payload
/// ownership depends on the event.

//! Parameters, return value and failure states
/// Check type before reading window, keyboard, pointer or user-event members. Never retain
/// arbitrary event pointers past their contract.
/// No function result. The queue fills caller-owned event storage.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_09
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.09-SDL-Event/Example.cpp
