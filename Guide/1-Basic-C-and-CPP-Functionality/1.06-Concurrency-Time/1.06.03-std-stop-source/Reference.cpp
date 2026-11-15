//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.03] std::stop_source
//! ============================================================================
/// Index category: Threads and Cooperative Cancellation
/// Header / Library: <stop_token> · C++20 standard library

//! Signature / Prototype
/// stop_source();
/// stop_token get_token() const noexcept;
/// bool request_stop() noexcept;

//! Definition and cost
/// Owns the capability to request a stop on shared stop state. The first successful request sets
/// the state and runs registered callbacks. A callback can execute synchronously on the
/// requesting thread.

//! Parameters, return value and failure states
/// Input. Give observers tokens. Call request_stop outside locks that callbacks or shutdown paths
/// may need.
/// Outcome. Returns true for the first successful request. Repeated requests or a source without
/// state return false.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_03
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.03-std-stop-source/Example.cpp
