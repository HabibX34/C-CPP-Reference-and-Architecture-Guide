//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.01] std::thread
//! ============================================================================
/// Index category: Threads and Cooperative Cancellation
/// Header / Library: <thread> · C++11 standard library. Use the platform's thread linkage.

//! Signature / Prototype
/// template<class F, class... Args> explicit thread(F&& f, Args&&... args);
/// bool joinable() const noexcept;
/// void join();
/// ~thread();

//! Definition and cost
/// Starts a thread of execution and owns its association with the C++ handle. Callable and
/// argument values are prepared for the new thread. An exception escaping the thread function
/// invokes terminate.

//! Parameters, return value and failure states
/// Input. Pass a callable and its arguments. Use a deliberate borrowing mechanism, and keep
/// borrowed state alive through join.
/// Outcome. Construction and join can throw system_error. Destruction of a joinable thread
/// invokes terminate.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_01
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.01-std-thread/Example.cpp
