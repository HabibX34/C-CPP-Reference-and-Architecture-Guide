//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.04] std::stop_token
//! ============================================================================
/// <stop_token> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A copyable observation handle for shared stop state. A default token has no state. Stop remains
/// requested after the last requesting source is destroyed if the shared state records an earlier
/// request.
//! Parameters and outcome
/// Input. Pass by value to cancellable components, or provide a default token when no source
/// exists.
/// Outcome. stop_requested reports the recorded stop flag. stop_possible indicates whether the
/// associated state can report a stop.
/// Language  C++20

//# Standalone source

#include <stop_token>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.04] std::stop_token: A copyable observation handle for shared stop state. A default
    //# token has no state. Stop remains requested after the last requesting source is destroyed if
    //# the shared state records an earlier request.
    const std::stop_token absent;
    std::stop_source source;
    const auto token = source.get_token();
    source.request_stop();
    return !absent.stop_possible() && token.stop_requested() ? 0 : 1;
}
