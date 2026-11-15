//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.16] ProcessSpec
//! ============================================================================
/// Index category: Asynchronous Orchestration
/// Header / Library: main.cpp · guide C++20 runner on Win32

//! Signature / Prototype
/// struct ProcessSpec;

//! Definition and cost
/// Carries an executable, arguments, input bytes, optional cwd and cancellation policy as
/// separate fields. The default environment is inherited by explicit policy.

//! Parameters, return value and failure states
/// Supply an absolute path to a trusted executable and bounded input. Use Unicode strings for
/// Windows arguments.
/// Validation rejects embedded nulls, invalid paths and unsupported bounds before spawning.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_16
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.16-ProcessSpec/Example.cpp
