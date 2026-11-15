//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.21] std::fflush
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Delivers unwritten output to the host environment. A null argument flushes all streams for which
/// the operation is defined. ISO C does not define fflush on an input stream, or on an update
/// stream whose last operation was input.
//! Parameters and outcome
/// Input. Provide an output stream, a suitable update stream or null.
/// Outcome. Returns zero or EOF. An output flush is separate from OS-specific durability
/// guarantees.
/// Language  C++20

//# Standalone source

#include <cstdio>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    if (std::fputs("starting\n", stdout) == EOF)
        return 1;
    //# [1.01.21] std::fflush: Delivers unwritten output to the host environment. A null argument
    //# flushes all streams for which the operation is defined. ISO C does not define fflush on an
    //# input stream, or on an update stream whose last operation was input.
    return std::fflush(stdout) == 0 ? 0 : 1;
}
