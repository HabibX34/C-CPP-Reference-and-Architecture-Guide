//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.20] std::async
//! ============================================================================
/// <future> · C++11 standard library. Selected explicit-policy overload.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Associates a callable and its result with a shared state. launch::async requests asynchronous
/// execution. launch::deferred evaluates on a suitable waiting call. If the implementation may
/// choose either policy, latency and parallelism can vary.
//! Parameters and outcome
/// Input. Supply the policy, callable and arguments. Prefer explicit policy when the execution
/// contract matters.
/// Outcome. Returns a future. The callable's exception is stored for the consumer. Releasing the
/// last reference to some async-created shared states can block.
/// Language  C++20

//# Standalone source

#include <future>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.20] std::async: Associates a callable and its result with a shared state. launch::async
    //# requests asynchronous execution. launch::deferred evaluates on a suitable waiting call. If the
    //# implementation may choose either policy, latency and parallelism can vary.
    auto result = std::async(std::launch::async, [] { return 17; });
    return result.get() == 17 ? 0 : 1;
}
