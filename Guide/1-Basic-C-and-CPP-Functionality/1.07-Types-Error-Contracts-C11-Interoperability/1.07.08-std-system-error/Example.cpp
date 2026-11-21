//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.08] std::system_error
//! ============================================================================
/// <system_error> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Carries an error_code with explanatory context in an exception. An outer handler can retain the
/// domain and code while deciding whether to retry or report the failure.
//! Parameters and outcome
/// Input. Supply the originating error_code and context. Preserve the original code through
/// translation when callers need it.
/// Outcome. code returns the stored error by const reference. what supplies text for diagnostics.
/// Language  C++20

//# Standalone source

#include <system_error>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    try {
        //# [1.07.08] std::system_error: Carries an error_code with explanatory context in an exception.
        //# An outer handler can retain the domain and code while deciding whether to retry or report the
        //# failure.
        throw std::system_error{std::make_error_code(std::errc::permission_denied), "open report"};
    } catch (const std::system_error &error) {
        return error.code() == std::errc::permission_denied ? 0 : 1;
    }
}
