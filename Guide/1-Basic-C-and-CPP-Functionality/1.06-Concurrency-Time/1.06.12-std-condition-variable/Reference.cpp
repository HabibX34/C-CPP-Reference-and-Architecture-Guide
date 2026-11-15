//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.12] std::condition_variable
//! ============================================================================
/// Index category: Waiting and Coordination
/// Header / Library: <condition_variable> · C++11 standard library

//! Signature / Prototype
/// void wait(unique_lock<mutex>& lock);
/// template<class Predicate> void wait(unique_lock<mutex>& lock, Predicate pred);
/// void notify_one() noexcept;
/// void notify_all() noexcept;

//! Definition and cost
/// Wait releases the lock and enters a wait atomically with respect to the condition-variable
/// protocol, then reacquires the lock before returning. The predicate overload loops because
/// notifications can arrive before waiting and wakeups can be spurious.

//! Parameters, return value and failure states
/// Input. Pass an owning unique_lock. Protect the predicate state with the same mutex used by
/// waiters.
/// Outcome. The predicate overload returns with the lock held and pred true, or propagates
/// applicable predicate exceptions.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_12
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.12-std-condition-variable/Example.cpp
