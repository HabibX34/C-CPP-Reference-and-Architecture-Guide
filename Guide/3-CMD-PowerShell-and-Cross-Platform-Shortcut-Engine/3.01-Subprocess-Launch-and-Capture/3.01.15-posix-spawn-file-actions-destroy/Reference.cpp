//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.15] posix_spawn_file_actions_destroy
//! ============================================================================
/// Index category: POSIX Descriptor Cleanup
/// Header / Library: <spawn.h> · POSIX libc

//! Signature / Prototype
/// int posix_spawn_file_actions_destroy(posix_spawn_file_actions_t* actions);

//! Definition and cost
/// Releases resources belonging to the action object. It does not close the original descriptors
/// owned by the parent.

//! Parameters, return value and failure states
/// Pass an initialized action collection after the spawn attempt.
/// Returns 0 or a direct error number. Treat the destroyed collection as unusable until
/// reinitialized.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_3_01_15
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.01-Subprocess-Launch-and-Capture/3.01.15-posix-spawn-file-actions-destroy/Example.cpp
