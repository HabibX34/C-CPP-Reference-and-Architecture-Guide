//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.07] std::error_code
//! ============================================================================
/// <system_error> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Pairs an integer status with an error_category. The category gives the status domain and can
/// provide portable condition mapping. Preserve the code and category together in diagnostics.
//! Parameters and outcome
/// Input. Use the category that defines the native status. Capture the value before subsequent
/// native calls can overwrite it.
/// Outcome. The boolean test is true when value() is nonzero. A category-aware comparison can match
/// an error condition.
/// Language  C++20

//# Standalone source

#include <system_error>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const auto error = std::make_error_code(std::errc::invalid_argument);
    return error && error == std::errc::invalid_argument ? 0 : 1;
}
