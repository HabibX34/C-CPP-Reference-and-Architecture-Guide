//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.04] std::stop_token
//! ============================================================================
/// Index category: Threads and Cooperative Cancellation
/// Header / Library: <stop_token> · C++20 standard library

//! Signature / Prototype
/// stop_token() noexcept;
/// bool stop_requested() const noexcept;
/// bool stop_possible() const noexcept;

//! Definition and cost
/// A copyable observation handle for shared stop state. A default token has no state. Stop
/// remains requested after the last requesting source is destroyed if the shared state records an
/// earlier request.

//! Parameters, return value and failure states
/// Input. Pass by value to cancellable components, or provide a default token when no source
/// exists.
/// Outcome. stop_requested reports the recorded stop flag. stop_possible indicates whether the
/// associated state can report a stop.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_04
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.04-std-stop-token/Example.cpp
