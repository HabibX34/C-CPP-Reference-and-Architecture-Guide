//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.05] std::stop_callback
//! ============================================================================
/// Index category: Threads and Cooperative Cancellation
/// Header / Library: <stop_token> · C++20 standard library

//! Signature / Prototype
/// template<class Callback> class stop_callback;
/// template<class C> explicit stop_callback(const stop_token& st, C&& cb)
///   noexcept(is_nothrow_constructible_v<Callback, C>);
/// template<class C> explicit stop_callback(stop_token&& st, C&& cb)
///   noexcept(is_nothrow_constructible_v<Callback, C>);
/// ~stop_callback();

//! Definition and cost
/// Registers a callable with a token's stop state for the callback object's lifetime. Registering
/// after stop was requested can invoke the callable during construction. Destruction can
/// synchronize with a running callback on another thread.

//! Parameters, return value and failure states
/// Input. Provide a token and a valid callable. Keep captures alive and keep the callback short
/// and nonthrowing.
/// Outcome. The callable runs at most once for this registration. An exception escaping the
/// callback calls terminate.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_05
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.05-std-stop-callback/Example.cpp
