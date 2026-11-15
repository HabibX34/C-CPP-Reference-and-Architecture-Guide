//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.09] std::scoped_lock
//! ============================================================================
/// Index category: Locks and Protected State
/// Header / Library: <mutex> · C++17 standard library

//! Signature / Prototype
/// template<class... MutexTypes> class scoped_lock;
/// explicit scoped_lock(MutexTypes&... m);
/// ~scoped_lock();

//! Definition and cost
/// Acquires all supplied mutexes and releases them at scope exit. For multiple mutexes it uses
/// the deadlock-avoidance behavior of std::lock. It does not remove deadlock risks from unrelated
/// locks already held by a caller.

//! Parameters, return value and failure states
/// Input. Pass distinct compatible mutexes that outlive the guard.
/// Outcome. On successful construction it owns the set. If acquisition throws, acquired mutexes
/// are released as required by the locking operation.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_09
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.09-std-scoped-lock/Example.cpp
