//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.02] std::cerr
//! ============================================================================
/// <iostream> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// The standard diagnostic stream is associated with stderr. Its initial unitbuf flag requests a
/// flush after each formatted operation, and it is initially tied to cout. Frequent small
/// diagnostic writes can therefore add latency.
//! Parameters and outcome
/// Input. Insert diagnostic fields using the same formatted interface as cout.
/// Outcome. The ostream state reports failures. Coordinate writes if complete messages from
/// different threads must stay intact.
/// Language  C++20

//# Standalone source

#include <iostream>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.01.02] std::cerr: The standard diagnostic stream is associated with stderr. Its initial
    //# unitbuf flag requests a flush after each formatted operation, and it is initially tied to
    //# cout. Frequent small diagnostic writes can therefore add latency.
    std::cerr << "warning: optional cache disabled\n";
    return std::cerr ? 0 : 1;
}
