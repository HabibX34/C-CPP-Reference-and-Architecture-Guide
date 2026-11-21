//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.02] posix_spawn
//! ============================================================================
/// Index category: Process Creation
/// Header / Library: <spawn.h> and <unistd.h> · POSIX libc

//! Signature / Prototype
/// int posix_spawn(pid_t* pid, const char* path, const posix_spawn_file_actions_t* actions, const posix_spawnattr_t* attr, char* const argv[], char* const envp[]);

//! Definition and cost
/// Starts a program with specified descriptor and attribute actions. It reduces child-side code
/// in a multithreaded launcher.

//! Parameters, return value and failure states
/// Supply a path, null-terminated argv and envp arrays and optional initialized actions and
/// attributes.
/// Returns 0 and writes pid, or an error number directly. Wait for the child and handle
/// startup-related exit status.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_02
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.02-posix-spawn/Example.cpp
