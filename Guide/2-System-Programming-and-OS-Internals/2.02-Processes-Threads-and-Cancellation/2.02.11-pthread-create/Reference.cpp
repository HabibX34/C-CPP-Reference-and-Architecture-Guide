//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.11] pthread_create
//! ============================================================================
/// Index category: Native Worker Threads
/// Header / Library: <pthread.h> · POSIX thread support

//! Signature / Prototype
/// int pthread_create(pthread_t* thread, const pthread_attr_t* attr, void* (*start)(void*), void* arg);

//! Definition and cost
/// Starts a native thread in the process. The thread can run before the creator continues.

//! Parameters, return value and failure states
/// Pass result storage, optional attributes, a compatible entry function and state that outlives
/// the worker.
/// Returns 0 or an error number directly. Join or detach a joinable thread.

//! Platform and build
/// Linux and macOS
/// From the repository root: cmake --build build --target guide_2_02_11
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.02-Processes-Threads-and-Cancellation/2.02.11-pthread-create/Example.cpp
