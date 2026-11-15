//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.06] CreateNamedPipeW
//! ============================================================================
/// Index category: Named Pipes
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// HANDLE WINAPI CreateNamedPipeW(LPCWSTR name, DWORD openMode, DWORD pipeMode, DWORD maxInstances, DWORD outSize, DWORD inSize, DWORD timeout, LPSECURITY_ATTRIBUTES attributes);

//! Definition and cost
/// Creates a server-side named pipe instance. Mode configures access, buffering, transmission
/// type and connection behavior.

//! Parameters, return value and failure states
/// Use a local pipe name, an access policy and the correct overlapped flag. Limit remote access
/// or add authentication as required.
/// Returns a handle or INVALID_HANDLE_VALUE.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_03_06
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.06-CreateNamedPipeW/Example.cpp
