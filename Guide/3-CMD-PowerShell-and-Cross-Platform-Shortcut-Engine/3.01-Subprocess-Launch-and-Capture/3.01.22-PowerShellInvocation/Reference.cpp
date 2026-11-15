//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.22] PowerShellInvocation
//! ============================================================================
/// Index category: Shell Choice and Quoting
/// Header / Library: main.cpp · guide C++20 runner on Win32

//! Signature / Prototype
/// struct PowerShellInvocation;

//! Definition and cost
/// Constructs argv for a trusted script file using NoProfile, NonInteractive and File. Structured
/// process arguments reach the host before PowerShell binds script parameters.

//! Parameters, return value and failure states
/// Use an absolute script path and validated script arguments. Select the intended powershell.exe
/// or pwsh executable explicitly.
/// Returns argv for the runner. Execution policy and script errors still apply.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_3_01_22
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.22-PowerShellInvocation/Example.cpp
