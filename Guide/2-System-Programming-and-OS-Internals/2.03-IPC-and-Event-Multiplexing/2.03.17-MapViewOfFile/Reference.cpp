//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.17] MapViewOfFile
//! ============================================================================
/// Index category: Shared Memory and Mappings
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// LPVOID WINAPI MapViewOfFile(HANDLE mapping, DWORD access, DWORD offsetHigh, DWORD offsetLow, SIZE_T bytesToMap);

//! Definition and cost
/// Maps a view of the object into process virtual address space. Offset alignment follows the
/// system allocation granularity.

//! Parameters, return value and failure states
/// Pass mapping, access, aligned offset and length or documented zero-length mode. Synchronize
/// shared access separately.
/// Returns the base address or null. Unmap the original base with UnmapViewOfFile.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_03_17
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.17-MapViewOfFile/Example.cpp
