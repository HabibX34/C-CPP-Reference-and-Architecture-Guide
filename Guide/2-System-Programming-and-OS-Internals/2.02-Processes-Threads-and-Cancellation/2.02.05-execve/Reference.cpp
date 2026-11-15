//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.05] execve
//! ============================================================================
/// Index category: Process Creation
/// Header / Library: <spawn.h> and <unistd.h> · POSIX libc

//! Signature / Prototype
/// int execve(const char* path, char* const argv[], char* const envp[]);

//! Definition and cost
/// Replaces the calling process image. Descriptors survive unless configured close-on-exec or
/// otherwise affected by exec.

//! Parameters, return value and failure states
/// Pass an executable path and null-terminated argument and environment arrays. Ensure the error
/// branch exits or recovers explicitly.
/// Returns only on failure, with -1 and errno. Success keeps the PID and starts the new program.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_05
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.05-execve/Example.cpp
