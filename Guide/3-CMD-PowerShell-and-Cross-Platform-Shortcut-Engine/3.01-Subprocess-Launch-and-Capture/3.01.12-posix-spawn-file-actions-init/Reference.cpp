//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.12] posix_spawn_file_actions_init
//! ============================================================================
/// Index category: POSIX Spawn Actions
/// Header / Library: <spawn.h> · POSIX libc

//! Signature / Prototype
/// int posix_spawn_file_actions_init(posix_spawn_file_actions_t* actions);

//! Definition and cost
/// Initializes a mutable collection of actions the child applies before exec.

//! Parameters, return value and failure states
/// Pass uninitialized file-actions storage with the correct type. Destroy only after successful
/// initialization.
/// Returns 0 or a direct error number.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_12
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.12-posix-spawn-file-actions-init/Example.cpp
