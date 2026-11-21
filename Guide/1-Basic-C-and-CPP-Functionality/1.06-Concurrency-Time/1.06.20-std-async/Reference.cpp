//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.20] std::async
//! ============================================================================
/// Index category: Asynchronous Results
/// Header / Library: <future> · C++11 standard library. Selected explicit-policy overload.

//! Signature / Prototype
/// template<class F, class... Args>
///   [[nodiscard]] future<invoke_result_t<decay_t<F>, decay_t<Args>...>>
///     async(launch policy, F&& f, Args&&... args);

//! Definition and cost
/// Associates a callable and its result with a shared state. launch::async requests asynchronous
/// execution. launch::deferred evaluates on a suitable waiting call. If the implementation may
/// choose either policy, latency and parallelism can vary.

//! Parameters, return value and failure states
/// Input. Supply the policy, callable and arguments. Prefer explicit policy when the execution
/// contract matters.
/// Outcome. Returns a future. The callable's exception is stored for the consumer. Releasing the
/// last reference to some async-created shared states can block.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_20
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.20-std-async/Example.cpp
