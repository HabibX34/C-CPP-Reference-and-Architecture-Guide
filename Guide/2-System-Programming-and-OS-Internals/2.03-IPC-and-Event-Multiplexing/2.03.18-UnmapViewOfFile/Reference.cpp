//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.18] UnmapViewOfFile
//! ============================================================================
/// Index category: Shared Memory and Mappings
/// Header / Library: <windows.h> · Kernel32.lib

//! Signature / Prototype
/// BOOL WINAPI UnmapViewOfFile(LPCVOID baseAddress);

//! Definition and cost
/// Removes a view from this process. Other processes and mapping handles can keep the backing
/// object alive.

//! Parameters, return value and failure states
/// Pass the exact base returned by the mapping call. Stop using all aliases first.
/// Returns BOOL. Unmapping is distinct from an explicit persistence guarantee.

//! Platform and build
/// Windows
/// From the repository root: cmake --build build --target guide_2_03_18
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.18-UnmapViewOfFile/Example.cpp
