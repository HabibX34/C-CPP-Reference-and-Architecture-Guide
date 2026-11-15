//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.19] shm_open
//! ============================================================================
/// Index category: Shared Memory and Mappings
/// Header / Library: <sys/mman.h> and <fcntl.h> · POSIX libc

//! Signature / Prototype
/// int shm_open(const char* name, int oflag, mode_t mode);

//! Definition and cost
/// Opens or creates a POSIX shared-memory object. New objects generally need sizing with
/// ftruncate before mapping.

//! Parameters, return value and failure states
/// Use a valid slash-prefixed name, access flags and permissions. Use exclusive creation when
/// establishing ownership.
/// Returns a descriptor or -1 with errno. shm_unlink removes the name while existing references
/// can survive.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_19
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.19-shm-open/Example.cpp
