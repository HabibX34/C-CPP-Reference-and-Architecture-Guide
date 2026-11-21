//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.01] std::cout
//! ============================================================================
/// <iostream> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// The standard output stream is associated with stdout. Formatted insertion uses its stream
/// buffer, formatting flags and locale. A newline and a flush are distinct operations. A flush only
/// advances data through the stream layer.
//! Parameters and outcome
/// Input. Insert values through operator<<. Chain operations through the returned ostream
/// reference.
/// Outcome. Inspect the stream state after output. An enabled exception mask can turn state changes
/// into ios_base::failure.
/// Language  C++20

//# Standalone source

#include <iostream>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr int frames = 120;
    //# [1.01.01] std::cout: The standard output stream is associated with stdout. Formatted insertion
    //# uses its stream buffer, formatting flags and locale. A newline and a flush are distinct
    //# operations. A flush only advances data through the stream layer.
    std::cout << "frames=" << frames << '\n';
    std::cout.flush();
    return std::cout ? 0 : 1;
}
