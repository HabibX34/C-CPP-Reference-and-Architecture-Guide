//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.07] std::lock_guard
//! ============================================================================
/// Index category: Locks and Protected State
/// Header / Library: <mutex> · C++11 standard library

//! Signature / Prototype
/// template<class Mutex> class lock_guard;
/// explicit lock_guard(mutex_type& m);
/// lock_guard(mutex_type& m, adopt_lock_t);
/// ~lock_guard();

//! Definition and cost
/// Manages one lock for its scope. The normal constructor locks and the destructor unlocks. The
/// adoption form assumes ownership already held by the calling thread.

//! Parameters, return value and failure states
/// Input. Supply a compatible mutex that outlives the guard. Give the guard a name to retain it
/// for the intended scope.
/// Outcome. Construction can propagate a lock failure. Successful construction ensures cleanup on
/// both normal and exceptional exit.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_07
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.07-std-lock-guard/Example.cpp
