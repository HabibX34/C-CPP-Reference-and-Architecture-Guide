//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.10] std::source_location
//! ============================================================================
/// <source_location> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Captures source metadata, including when a helper uses current() in a default argument. The
/// default-argument form is intended to capture the call site without a wrapper macro.
//! Parameters and outcome
/// Input. Call current or use it as a default argument for a source_location parameter.
/// Outcome. Returns a value object. File and function spelling are implementation-defined. Do not
/// treat build paths as safe public telemetry.
/// Language  C++20

//# Standalone source

#include <source_location>

//# [1.07.10] std::source_location: Captures source metadata, including when a helper uses
//# current() in a default argument. The default-argument form is intended to capture the call
//# site without a wrapper macro.
constexpr auto caller_line(std::source_location loc = std::source_location::current()) {
    return loc.line();
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const auto actual = caller_line();
    return actual == __LINE__ - 1 ? 0 : 1;
}
