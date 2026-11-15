//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.15] std::latch
//! ============================================================================
/// Index category: Waiting and Coordination
/// Header / Library: <latch> · C++20 standard library

//! Signature / Prototype
/// constexpr explicit latch(ptrdiff_t expected);
/// void count_down(ptrdiff_t update = 1);
/// bool try_wait() const noexcept;
/// void wait() const;

//! Definition and cost
/// Coordinates one countdown to zero. A successful wait at zero observes work published through
/// the latch's synchronization. The count cannot reset for a second phase.

//! Parameters, return value and failure states
/// Input. Provide an initial count in range and do not decrement by more than the remaining
/// count.
/// Outcome. wait blocks until zero. try_wait may return false spuriously.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_15
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.15-std-latch/Example.cpp
