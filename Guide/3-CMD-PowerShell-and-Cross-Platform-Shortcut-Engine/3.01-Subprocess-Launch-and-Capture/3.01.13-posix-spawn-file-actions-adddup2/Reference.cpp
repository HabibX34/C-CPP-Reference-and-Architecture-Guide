//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.13] posix_spawn_file_actions_adddup2
//! ============================================================================
/// Index category: POSIX Spawn Actions
/// Header / Library: <spawn.h> · POSIX libc

//! Signature / Prototype
/// int posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t* actions, int fildes, int newfildes);

//! Definition and cost
/// Records an ordered descriptor duplication, typically onto standard input, output or error.

//! Parameters, return value and failure states
/// Pass initialized actions and valid descriptor numbers for the intended child state. Place
/// duplications before conflicting closes.
/// Returns 0 or a direct error number for registration. Actual descriptor action failures can
/// surface at spawn or in the child exit status.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_13
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.13-posix-spawn-file-actions-adddup2/Example.cpp
