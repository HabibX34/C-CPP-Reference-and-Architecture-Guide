//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.22] std::format
//! ============================================================================
/// <format> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Builds a string using each argument's formatter. Literal format strings receive compile-time
/// checking in conforming C++20 libraries with the applicable defect resolutions. The result can
/// require allocation.
//! Parameters and outcome
/// Input. Provide format-compatible arguments and optionally a locale. A format string from
/// configuration needs a runtime formatting interface.
/// Outcome. Returns an owning string. Allocation, custom formatters and runtime formatting checks
/// can throw.
/// Language  C++20

//# Standalone source

#include <format>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.01.22] std::format: Builds a string using each argument's formatter. Literal format strings
    //# receive compile-time checking in conforming C++20 libraries with the applicable defect
    //# resolutions. The result can require allocation.
    const auto filename = std::format("frame_{:04d}.raw", 21);
    return filename == "frame_0021.raw" ? 0 : 1;
}
