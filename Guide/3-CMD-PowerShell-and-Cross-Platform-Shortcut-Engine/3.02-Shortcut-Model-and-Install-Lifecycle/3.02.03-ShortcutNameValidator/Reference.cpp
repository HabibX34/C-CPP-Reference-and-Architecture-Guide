//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.03] ShortcutNameValidator
//! ============================================================================
/// Index category: Validated Definitions
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// struct ShortcutNameValidator;

//! Definition and cost
/// Checks a bounded ASCII identifier grammar shared by the example's generated startup
/// integrations. Names can be mapped to shell-specific spellings deliberately.

//! Parameters, return value and failure states
/// Pass a string view and reserve protected command names. The example allows lowercase ASCII,
/// digits after the first character and underscores.
/// Returns bool. Invalid names must not reach source rendering.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_03
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.03-ShortcutNameValidator/Example.cpp
