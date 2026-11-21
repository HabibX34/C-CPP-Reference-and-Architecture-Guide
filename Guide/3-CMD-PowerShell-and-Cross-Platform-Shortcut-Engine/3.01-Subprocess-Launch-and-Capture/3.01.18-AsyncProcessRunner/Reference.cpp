//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.18] AsyncProcessRunner
//! ============================================================================
/// Index category: Asynchronous Orchestration
/// Header / Library: main.cpp · guide C++20 runner on Win32

//! Signature / Prototype
/// struct AsyncProcessRunner;

//! Definition and cost
/// Starts suspended, assigns a kill-on-close Job, resumes, feeds stdin and drains both outputs
/// independently. Worker ownership bridges blocking pipe operations.

//! Parameters, return value and failure states
/// Pass a ProcessSpec. Consume its future off the GUI thread or via a dispatcher. Own all writes
/// and reads until completion.
/// Returns a future. Cancellation terminates the Job and allows pipe cleanup. A failed launch
/// propagates an exception.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_18
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.18-AsyncProcessRunner/Example.cpp
