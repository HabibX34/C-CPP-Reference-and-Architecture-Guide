//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.03] posix_spawnp
//! ============================================================================
/// Index category: Process Creation
/// Header / Library: <spawn.h> and <unistd.h> · POSIX libc

//! Signature / Prototype
/// int posix_spawnp(pid_t* pid, const char* file, const posix_spawn_file_actions_t* actions, const posix_spawnattr_t* attr, char* const argv[], char* const envp[]);

//! Definition and cost
/// Like posix_spawn, with an executable search when the file operand has no slash.

//! Parameters, return value and failure states
/// Use a trusted PATH. Pass explicit arrays and optional initialized actions.
/// Returns 0 or a direct error number. Reap the child after a successful spawn.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_03
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.03-posix-spawnp/Example.cpp
