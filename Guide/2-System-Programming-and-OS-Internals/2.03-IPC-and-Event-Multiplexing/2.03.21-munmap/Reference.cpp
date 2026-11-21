//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.21] munmap
//! ============================================================================
/// Index category: Shared Memory and Mappings
/// Header / Library: <sys/mman.h> and <fcntl.h> · POSIX libc

//! Signature / Prototype
/// int munmap(void* addr, size_t len);

//! Definition and cost
/// Removes virtual mappings over the specified range. Aliases into unmapped pages become invalid.

//! Parameters, return value and failure states
/// Pass a page-aligned base and valid length. Quiesce readers before unmapping.
/// Returns 0 or -1 with errno.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_21
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.21-munmap/Example.cpp
