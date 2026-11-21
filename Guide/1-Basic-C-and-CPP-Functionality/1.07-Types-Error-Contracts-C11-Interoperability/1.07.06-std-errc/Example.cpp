//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.06] std::errc
//! ============================================================================
/// <system_error> · C++11 standard library. Also used by <charconv>.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Names portable conditions corresponding to POSIX-style error categories. The numeric values are
/// tied to the corresponding platform macros. An error code's category determines how it maps to a
/// condition.
//! Parameters and outcome
/// Input. Use the named enumerator and its category conversion. For <charconv>, compare the
/// returned enum value directly.
/// Outcome. A comparison can report a portable condition for a native error. Raw integer equality
/// alone loses category information.
/// Language  C++20

//# Standalone source

#include <system_error>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.07.06] std::errc: Names portable conditions corresponding to POSIX-style error categories.
    //# The numeric values are tied to the corresponding platform macros. An error code's category
    //# determines how it maps to a condition.
    const auto denied = std::make_error_condition(std::errc::permission_denied);
    return denied == std::errc::permission_denied ? 0 : 1;
}
