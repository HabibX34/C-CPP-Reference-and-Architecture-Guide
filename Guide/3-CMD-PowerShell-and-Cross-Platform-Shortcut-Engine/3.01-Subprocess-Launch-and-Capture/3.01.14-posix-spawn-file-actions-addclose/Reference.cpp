//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.14] posix_spawn_file_actions_addclose
//! ============================================================================
/// Index category: POSIX Descriptor Cleanup
/// Header / Library: <spawn.h> · POSIX libc

//! Signature / Prototype
/// int posix_spawn_file_actions_addclose(posix_spawn_file_actions_t* actions, int fildes);

//! Definition and cost
/// Records a child-side close. Closing unused writer descriptors is required for deterministic
/// EOF in the reader.

//! Parameters, return value and failure states
/// Pass initialized actions and a valid descriptor number. Preserve descriptors needed by later
/// actions.
/// Returns 0 or a direct error number for registration.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_14
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.14-posix-spawn-file-actions-addclose/Example.cpp
