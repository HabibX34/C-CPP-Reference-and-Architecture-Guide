//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01.03] SDL_GetError
//! ============================================================================
/// Index category: Initialize and Shut Down
/// Header / Library: <SDL3/SDL.h> · SDL3::SDL3

//! Signature / Prototype
/// const char* SDL_GetError(void);

//! Definition and cost
/// Returns the current thread's SDL error text. A previous error can remain after a successful
/// call.

//! Parameters, return value and failure states
/// Call immediately after a failing SDL operation. Copy the text if retaining it.
/// Returns a borrowed string. Use the operation's result to decide whether an error occurred.

//! Platform and build
/// Windows, Linux and macOS · SDL3 3.2 or newer
/// From the repository root: cmake --build build --target guide_4_01_03
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.01-SDL3-Lifecycle-and-Event-Loop/4.01.03-SDL-GetError/Example.cpp
