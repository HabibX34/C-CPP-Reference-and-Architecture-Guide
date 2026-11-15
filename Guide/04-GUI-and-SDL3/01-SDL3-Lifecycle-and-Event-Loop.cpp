//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.01] SDL3 Lifecycle and Event Loop
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Initialize and Shut Down

//! ================================================================
//! [4.01.01] SDL_Init
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_Init(SDL_InitFlags flags);
///
//! Core Definition
/// Initializes requested subsystems and their dependencies. Video and UI operations follow SDL's
/// main-thread rules.
//! Parameters and Return Value
/// Pass flags such as SDL_INIT_VIDEO. Initialize before creating video resources.
/// Returns true or false. Inspect SDL_GetError on failure.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.01.02] SDL_Quit
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// void SDL_Quit(void);
///
//! Core Definition
/// Shuts down SDL subsystems and global state. Order application-owned resources before global
/// shutdown.
//! Parameters and Return Value
/// Call on the main thread after stopping workers that use SDL and destroying dependent resources.
/// Returns void. Initialize again before creating new dependent objects.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.01.03] SDL_GetError
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// const char* SDL_GetError(void);
///
//! Core Definition
/// Returns the current thread's SDL error text. A previous error can remain after a successful
/// call.
//! Parameters and Return Value
/// Call immediately after a failing SDL operation. Copy the text if retaining it.
/// Returns a borrowed string. Use the operation's result to decide whether an error occurred.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! Window Management

//! ================================================================
//! [4.01.04] SDL_CreateWindow
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_Window* SDL_CreateWindow(const char* title, int w, int h, SDL_WindowFlags flags);
///
//! Core Definition
/// Creates a native window through SDL's chosen video backend. Window size and pixel size can
/// differ at high density.
//! Parameters and Return Value
/// Pass a UTF-8 title, positive logical dimensions and flags appropriate for the renderer. Call on
/// the main thread.
/// Returns a window pointer or null. Destroy owned windows with SDL_DestroyWindow.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.01.05] SDL_DestroyWindow
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// void SDL_DestroyWindow(SDL_Window* window);
///
//! Core Definition
/// Destroys SDL's window and its native resources. Retained IDs or pointers can no longer be used
/// as live windows.
//! Parameters and Return Value
/// Pass an owned window on the UI thread. Release the renderer and dependent resources first.
/// Returns void. Remove the window from the application registry.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.01.06] SDL_GetWindowSizeInPixels
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_GetWindowSizeInPixels(SDL_Window* window, int* w, int* h);
///
//! Core Definition
/// Queries the current backing pixel dimensions for a window. Pixel size affects render targets and
/// DPI-sensitive resources.
//! Parameters and Return Value
/// Pass the window and optional output pointers. Requery on pixel-size changes.
/// Returns bool and writes the requested dimensions on success.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! Events and Idle Waiting

//! ================================================================
//! [4.01.07] SDL_PollEvent
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_PollEvent(SDL_Event* event);
///
//! Core Definition
/// Retrieves a queued event without waiting, pumping on the main thread as appropriate.
//! Parameters and Return Value
/// Pass SDL_Event storage to consume the next event. Dispatch by type and window ID.
/// Returns true when an event is available, false when none is pending.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.01.08] SDL_WaitEventTimeout
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_WaitEventTimeout(SDL_Event* event, Sint32 timeoutMS);
///
//! Core Definition
/// Waits for an event up to a millisecond timeout. This supports an idle loop that avoids busy
/// polling.
//! Parameters and Return Value
/// Pass event storage and the timeout. Dispatch the returned event before draining the remaining
/// queue.
/// Returns true on an event. False can represent timeout or error. A timeout is normal in the
/// example.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.01.09] SDL_Event
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// typedef union SDL_Event SDL_Event;
///
//! Core Definition
/// A tagged union with a common event type field and type-specific payload. Event payload ownership
/// depends on the event.
//! Parameters and Return Value
/// Check type before reading window, keyboard, pointer or user-event members. Never retain
/// arbitrary event pointers past their contract.
/// No function result. The queue fills caller-owned event storage.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! UI State and DPI

//! ================================================================
//! [4.01.10] UiDispatcher
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// class UiDispatcher;
///
//! Core Definition
/// Queues bounded work for the UI thread and pushes a user event to wake the loop. The fallback
/// timeout ensures a dropped wake does not strand queued work.
//! Parameters and Return Value
/// Submit small callable tasks and avoid capturing dead UI objects. Drain only on the UI thread.
/// Post returns false when full. Exceptions from dispatched code follow the UI failure policy.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.01.11] WindowRegistry
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// class WindowRegistry;
///
//! Core Definition
/// Tracks live windows by SDL_WindowID and ties renderer state to window ownership. Events locate a
/// live target by ID.
//! Parameters and Return Value
/// Insert initialized window state and erase it on close. Treat events for unknown IDs as stale.
/// Lookup can miss normally. Destruction releases each owned renderer before its window.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.01.12] FrameScheduler
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// struct FrameScheduler;
///
//! Core Definition
/// Runs one iteration that waits when all windows are clean and drains events and posted work
/// before rendering.
//! Parameters and Return Value
/// Provide a window registry and dispatcher. Mark affected windows dirty on exposure, resize or
/// state changes.
/// Returns whether the event loop should continue. Rendering errors propagate with SDL diagnostics.
//# Complete example  Guide/Examples/sdl_window/main.cpp
