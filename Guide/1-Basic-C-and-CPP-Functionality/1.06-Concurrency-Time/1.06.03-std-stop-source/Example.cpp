//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.03] std::stop_source
//! ============================================================================
/// <stop_token> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Owns the capability to request a stop on shared stop state. The first successful request sets
/// the state and runs registered callbacks. A callback can execute synchronously on the requesting
/// thread.
//! Parameters and outcome
/// Input. Give observers tokens. Call request_stop outside locks that callbacks or shutdown paths
/// may need.
/// Outcome. Returns true for the first successful request. Repeated requests or a source without
/// state return false.
/// Language  C++20

//# Standalone source

#include <stop_token>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.03] std::stop_source: Owns the capability to request a stop on shared stop state. The
    //# first successful request sets the state and runs registered callbacks. A callback can execute
    //# synchronously on the requesting thread.
    std::stop_source shutdown;
    const auto token = shutdown.get_token();
    if (!shutdown.request_stop() || !token.stop_requested())
        return 1;
    return shutdown.request_stop() ? 1 : 0;
}
