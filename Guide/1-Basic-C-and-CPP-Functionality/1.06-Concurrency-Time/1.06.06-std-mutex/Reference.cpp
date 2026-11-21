//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.06] std::mutex
//! ============================================================================
/// Index category: Locks and Protected State
/// Header / Library: <mutex> · C++11 standard library

//! Signature / Prototype
/// constexpr mutex() noexcept;
/// void lock();
/// bool try_lock();
/// void unlock();

//! Definition and cost
/// Provides exclusive ownership for a critical section. A successful lock synchronizes with prior
/// release of the same mutex as specified. A mutex is non-recursive. Its object must outlive all
/// users.

//! Parameters, return value and failure states
/// Input. Lock before accessing protected state. Only the owning thread unlocks. Prefer an RAII
/// guard.
/// Outcome. lock blocks or can throw system_error. try_lock can return false even without another
/// owner.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_06
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.06-std-mutex/Example.cpp
