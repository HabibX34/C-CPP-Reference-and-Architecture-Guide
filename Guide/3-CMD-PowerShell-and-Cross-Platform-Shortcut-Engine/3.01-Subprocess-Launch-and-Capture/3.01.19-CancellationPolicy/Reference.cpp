//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.19] CancellationPolicy
//! ============================================================================
/// Index category: Asynchronous Orchestration
/// Header / Library: main.cpp · guide C++20 runner on Win32

//! Signature / Prototype
/// struct CancellationPolicy;

//! Definition and cost
/// Carries the wall-time limit, output byte budget and a cooperative stop token. The supervising
/// loop observes cancellation while the I/O workers drain.

//! Parameters, return value and failure states
/// Supply a positive bounded timeout and maximum retained bytes per stream. Decide whether
/// truncation is acceptable to the caller.
/// Deadline or token activation marks the result and initiates Job termination. Output still
/// drains to avoid producer blockage.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_19
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.19-CancellationPolicy/Example.cpp
