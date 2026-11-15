//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.01] CreatePipe
//! ============================================================================
/// Index category: Anonymous Pipes
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI CreatePipe(PHANDLE readPipe, PHANDLE writePipe, LPSECURITY_ATTRIBUTES attributes, DWORD size);

//! Definition and cost
/// Creates the two endpoints of an anonymous pipe. The size hint does not establish a protocol or
/// an exact capacity guarantee.

//! Parameters, return value and failure states
/// Provide output handles, optional inheritance attributes and a size hint. Close unused
/// endpoints in parent and child.
/// Returns BOOL. Anonymous pipe reads and writes in this example are synchronous.

//! Platform and build
/// Windows 10 or newer · current SDK
/// From the repository root: cmake --build build --target guide_2_03_01
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.01-CreatePipe/Example.cpp
