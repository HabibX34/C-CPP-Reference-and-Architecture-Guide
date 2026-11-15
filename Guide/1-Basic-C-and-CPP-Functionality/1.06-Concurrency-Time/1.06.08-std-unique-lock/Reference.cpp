//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.08] std::unique_lock
//! ============================================================================
/// Index category: Locks and Protected State
/// Header / Library: <mutex> · C++11 standard library

//! Signature / Prototype
/// template<class Mutex> class unique_lock;
/// explicit unique_lock(mutex_type& m);
/// unique_lock(mutex_type& m, defer_lock_t) noexcept;
/// bool owns_lock() const noexcept;
/// void unlock();

//! Definition and cost
/// A movable exclusive-lock handle with ownership state. It supports deferred acquisition, manual
/// unlock and the unlock-and-relock protocol used by condition_variable.

//! Parameters, return value and failure states
/// Input. Provide a live compatible mutex. Use defer_lock when acquisition will happen later.
/// Outcome. owns_lock reports whether the handle owns the lock. The destructor unlocks only while
/// owning it.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_08
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.08-std-unique-lock/Example.cpp
