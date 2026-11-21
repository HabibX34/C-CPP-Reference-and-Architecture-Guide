//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.17] std::atomic
//! ============================================================================
/// Index category: Atomics and Memory Ordering
/// Header / Library: <atomic> · C++11 standard library. wait and notification since C++20.

//! Signature / Prototype
/// template<class T> struct atomic;
/// void store(T, memory_order = memory_order::seq_cst) noexcept;
/// T load(memory_order = memory_order::seq_cst) const noexcept;
/// void wait(T, memory_order = memory_order::seq_cst) const noexcept;
/// void notify_one() noexcept;

//! Definition and cost
/// Provides atomic operations on its value with selected ordering. Atomic operations are not
/// necessarily lock-free. wait repeatedly compares the current value and can block while it
/// equals the old value. A transient value change can go unnoticed.

//! Parameters, return value and failure states
/// Input. Use a valid order for each operation. Publish a changed value before notification. Use
/// a separate design for lifetime and multi-field invariants.
/// Outcome. load returns a value. wait returns when its comparison observes a change. Check
/// lock-free properties where progress guarantees depend on them.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_17
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.17-std-atomic/Example.cpp
