//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.07] ConnectNamedPipe
//! ============================================================================
/// Index category: Named Pipes
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI ConnectNamedPipe(HANDLE pipe, LPOVERLAPPED overlapped);

//! Definition and cost
/// Accepts a client for a named pipe instance. A client can connect between server creation and
/// this call.

//! Parameters, return value and failure states
/// Pass a valid server instance. Supply persistent OVERLAPPED storage for an overlapped handle.
/// Handle ERROR_IO_PENDING and ERROR_PIPE_CONNECTED as distinct success paths. Other errors need
/// diagnosis.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_03_07
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.07-ConnectNamedPipe/Example.cpp
