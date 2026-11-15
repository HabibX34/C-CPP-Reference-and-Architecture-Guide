//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.12] pthread_join
//! ============================================================================
/// Index category: Native Worker Threads
/// Header / Library: <pthread.h> · POSIX thread support

//! Signature / Prototype
/// int pthread_join(pthread_t thread, void** value_ptr);

//! Definition and cost
/// Waits for a joinable thread and collects its result. Successful join synchronizes with thread
/// completion.

//! Parameters, return value and failure states
/// Pass the thread identifier and optionally result storage. Assign one joining owner.
/// Returns 0 or an error number directly.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_12
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.12-pthread-join/Example.cpp
