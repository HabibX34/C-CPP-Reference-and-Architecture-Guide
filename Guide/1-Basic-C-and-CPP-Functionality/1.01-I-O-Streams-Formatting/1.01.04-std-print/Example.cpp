//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.04] std::print
//! ============================================================================
/// <print> · C++23 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Formats arguments with the standard formatting machinery and writes to stdout or the specified C
/// stream. The format_string constructor checks a literal against its argument types. The ordinary
/// literal encoding affects the Unicode output path.
//! Parameters and outcome
/// Input. Provide a supported format, its arguments and an open output stream for the FILE*
/// overload.
/// Outcome. Returns void. An output failure can throw system_error. Formatting and allocation can
/// also throw.
/// Language  C++23

//# Standalone source

#include <cstdio>
#include <print>
#include <system_error>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    try {
        //# [1.01.04] std::print: Formats arguments with the standard formatting machinery and writes to
        //# stdout or the specified C stream. The format_string constructor checks a literal against its
        //# argument types. The ordinary literal encoding affects the Unicode output path.
        std::print(stdout, "frame={:04d}", 42);
        return std::fflush(stdout) == 0 ? 0 : 1;
    } catch (const std::system_error &) {
        return 1;
    }
}
