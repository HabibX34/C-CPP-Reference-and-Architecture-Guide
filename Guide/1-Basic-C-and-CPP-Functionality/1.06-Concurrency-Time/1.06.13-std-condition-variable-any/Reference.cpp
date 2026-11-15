//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.13] std::condition_variable_any
//! ============================================================================
/// Index category: Waiting and Coordination
/// Header / Library: <condition_variable> · C++11 standard library. Stop-aware overload since
/// C++20.

//! Signature / Prototype
/// template<class Lock, class Predicate>
///   bool wait(Lock& lock, stop_token stoken, Predicate pred);
/// void notify_one() noexcept;
/// void notify_all() noexcept;

//! Definition and cost
/// A condition variable that works with a broader lock interface. The selected overload also
/// observes stop state. It repeatedly evaluates the predicate and can return when cancellation
/// occurs before it becomes true.

//! Parameters, return value and failure states
/// Input. Pass an owning lock, a stop token and a predicate that inspects protected state.
/// Outcome. Returns the final predicate result, which can be true even when stop was requested.
/// The lock is held again on normal return.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_13
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.13-std-condition-variable-any/Example.cpp
