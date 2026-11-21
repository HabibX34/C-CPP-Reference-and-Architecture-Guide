//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.21] std::future
//! ============================================================================
/// <future> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Represents a unique consumer of an asynchronous shared state. A result or exception becomes
/// available after the provider completes. get waits if necessary and consumes the future's
/// association.
//! Parameters and outcome
/// Input. Obtain a future from a provider. Call get only on a valid future and only once for that
/// association.
/// Outcome. Returns the stored result, or rethrows the stored exception. wait does not retrieve or
/// consume the result.
/// Language  C++20

//# Standalone source

#include <future>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    auto result = std::async(std::launch::deferred, [] { return 9; });
    if (!result.valid())
        return 1;
    const int n = result.get();
    return n == 9 && !result.valid() ? 0 : 1;
}
