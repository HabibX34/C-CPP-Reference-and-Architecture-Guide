//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.14] std::counting_semaphore
//! ============================================================================
/// Index category: Waiting and Coordination
/// Header / Library: <semaphore> · C++20 standard library

//! Signature / Prototype
/// // The default least maximum count is implementation-defined.
/// template<ptrdiff_t LeastMaxValue> class counting_semaphore;
/// constexpr explicit counting_semaphore(ptrdiff_t desired);
/// void release(ptrdiff_t update = 1);
/// void acquire();
/// bool try_acquire() noexcept;

//! Definition and cost
/// Controls admission through a nonnegative permit count. acquire waits for and consumes a
/// permit. release adds permits and can wake waiters. A permit is separate from exclusive thread
/// ownership of a mutex.

//! Parameters, return value and failure states
/// Input. Set a valid initial count. Keep release within the semaphore's max and pair it with the
/// intended acquisitions.
/// Outcome. try_acquire can fail spuriously. acquire can block. Resource acquisition failure can
/// be reported through the specified synchronization error contract.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_14
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.14-std-counting-semaphore/Example.cpp
