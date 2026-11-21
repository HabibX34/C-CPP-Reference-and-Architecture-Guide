//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.11] std::shared_lock
//! ============================================================================
/// Index category: Locks and Protected State
/// Header / Library: <shared_mutex> · C++14 standard library

//! Signature / Prototype
/// template<class Mutex> class shared_lock;
/// explicit shared_lock(mutex_type& m);
/// bool owns_lock() const noexcept;
/// ~shared_lock();

//! Definition and cost
/// Owns shared access to a shared-lockable mutex. Its destructor releases shared ownership if
/// held. Borrowed references obtained under protection may require longer protection than the
/// local guard supplies.

//! Parameters, return value and failure states
/// Input. Supply a live shared-lockable mutex. Read or copy a consistent snapshot while the lock
/// is held.
/// Outcome. owns_lock reports handle state. A successful guard releases shared ownership at scope
/// exit.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_11
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.11-std-shared-lock/Example.cpp
