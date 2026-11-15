//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.10] FlushFileBuffers
//! ============================================================================
/// Index category: Atomic Replacement
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI FlushFileBuffers(HANDLE hFile);

//! Definition and cost
/// Flushes buffered information for a handle according to its underlying object. File flushing
/// can block and is distinct from replacing the directory entry.

//! Parameters, return value and failure states
/// Pass an appropriate writable file handle. Call before publishing a staged file.
/// Returns nonzero on success. Capture GetLastError after failure.

//! Platform and build
/// Windows · local volume
/// From the repository root: cmake --build build --target guide_2_01_10
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.10-FlushFileBuffers/Example.cpp
