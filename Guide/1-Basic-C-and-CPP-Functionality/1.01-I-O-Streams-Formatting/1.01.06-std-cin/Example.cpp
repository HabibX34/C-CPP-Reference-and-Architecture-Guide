//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.06] std::cin
//! ============================================================================
/// <iostream> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// The standard input stream is associated with stdin. Formatted extraction uses locale and stream
/// state. cin starts tied to cout, so input may flush pending output. Failed extraction can leave
/// later reads blocked by failbit until state and input are handled.
//! Parameters and outcome
/// Input. Pass a writable destination to operator>>. The character extraction below skips leading
/// whitespace by default.
/// Outcome. The returned stream reference indicates extraction failure. Distinguish EOF from an
/// invalid record if retry behavior depends on it.
/// Language  C++20
/// Sample stdin bytes  " q\n"

//# Standalone source

#include <iostream>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    char command{};
    //# [1.01.06] std::cin: The standard input stream is associated with stdin. Formatted extraction
    //# uses locale and stream state. cin starts tied to cout, so input may flush pending output.
    //# Failed extraction can leave later reads blocked by failbit until state and input are handled.
    if (!(std::cin >> command))
        return 1;
    return command == 'q' ? 0 : 2;
}
