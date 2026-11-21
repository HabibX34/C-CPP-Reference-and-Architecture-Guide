//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.03] std::printf
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Formats promoted variadic arguments and writes to stdout. The conversion specifiers determine
/// how the callee interprets each argument. A mismatched argument type or an untrusted format
/// string can cause undefined behavior.
//! Parameters and outcome
/// Input. Use a format string whose conversions match the promoted argument types. Use %zu for
/// size_t.
/// Outcome. Returns the number of characters transmitted, or a negative value on an output or
/// encoding error.
/// Language  C++20

//# Standalone source

#include <cstddef>
#include <cstdio>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::size_t bytes = 4096;
    //# [1.01.03] std::printf: Formats promoted variadic arguments and writes to stdout. The
    //# conversion specifiers determine how the callee interprets each argument. A mismatched argument
    //# type or an untrusted format string can cause undefined behavior.
    return std::printf("read=%zu bytes\n", bytes) < 0 ? 1 : 0;
}
