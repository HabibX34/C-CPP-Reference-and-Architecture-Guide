//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.05] std::stop_callback
//! ============================================================================
/// <stop_token> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Registers a callable with a token's stop state for the callback object's lifetime. Registering
/// after stop was requested can invoke the callable during construction. Destruction can
/// synchronize with a running callback on another thread.
//! Parameters and outcome
/// Input. Provide a token and a valid callable. Keep captures alive and keep the callback short and
/// nonthrowing.
/// Outcome. The callable runs at most once for this registration. An exception escaping the
/// callback calls terminate.
/// Language  C++20

//# Standalone source

#include <stop_token>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    bool notified = false;
    std::stop_source source;
    //# [1.06.05] std::stop_callback: Registers a callable with a token's stop state for the callback
    //# object's lifetime. Registering after stop was requested can invoke the callable during
    //# construction. Destruction can synchronize with a running callback on another thread.
    std::stop_callback on_stop(source.get_token(), [&]() noexcept { notified = true; });
    source.request_stop();
    return notified ? 0 : 1;
}
