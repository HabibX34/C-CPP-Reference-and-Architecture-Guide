//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.16] CreateFileMappingW
//! ============================================================================
/// Index category: Shared Memory and Mappings
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// HANDLE WINAPI CreateFileMappingW(HANDLE file, LPSECURITY_ATTRIBUTES attributes, DWORD protect, DWORD maxHigh, DWORD maxLow, LPCWSTR name);

//! Definition and cost
/// Creates a mapping object backed by a file or the paging file. A mapping handle and a mapped
/// view have distinct lifetimes.

//! Parameters, return value and failure states
/// Pass file or INVALID_HANDLE_VALUE for pagefile-backed storage, protection and size. Select a
/// naming and access policy for IPC.
/// Returns a handle or null. Named objects can already exist, with an existing size.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_03_16
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.16-CreateFileMappingW/Example.cpp
