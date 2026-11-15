//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.20] mmap
//! ============================================================================
/// Index category: Shared Memory and Mappings
/// Header / Library: <sys/mman.h> and <fcntl.h> · POSIX libc

//! Signature / Prototype
/// void* mmap(void* addr, size_t len, int prot, int flags, int fd, off_t off);

//! Definition and cost
/// Maps a file or other memory object at page granularity. MAP_SHARED changes can be visible to
/// other mappings.

//! Parameters, return value and failure states
/// Supply positive length, valid protection and flags and an aligned offset. Size backing files
/// before access.
/// Returns an address or MAP_FAILED with errno. Access beyond the backing object can fault.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_20
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.20-mmap/Example.cpp
