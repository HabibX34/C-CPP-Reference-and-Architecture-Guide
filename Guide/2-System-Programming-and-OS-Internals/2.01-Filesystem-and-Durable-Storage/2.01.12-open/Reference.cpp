//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.12] open
//! ============================================================================
/// Index category: POSIX File Descriptors
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc

//! Signature / Prototype
/// int open(const char* path, int oflag, ...);

//! Definition and cost
/// Creates an open file description and returns a descriptor referencing it. Creation can apply
/// the process umask.

//! Parameters, return value and failure states
/// Provide flags and pass a mode when O_CREAT requires it. Set O_CLOEXEC at acquisition when
/// available.
/// Returns a nonnegative descriptor or -1 with errno. A descriptor of 0 is valid.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_12
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.12-open/Example.cpp
