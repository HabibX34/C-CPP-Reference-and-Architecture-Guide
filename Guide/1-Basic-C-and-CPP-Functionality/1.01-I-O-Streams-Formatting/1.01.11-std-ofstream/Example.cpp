//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.11] std::ofstream
//! ============================================================================
/// <fstream> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// An owning output stream with a file buffer. Default output opening can create or truncate the
/// file. Buffered output may report failure during close even when insertion appeared successful.
//! Parameters and outcome
/// Input. Choose truncation or append intentionally. Use an explicit scratch destination for this
/// example.
/// Outcome. Test after open, write and explicit close if success matters. A flush or close is not a
/// durability barrier.
/// Language  C++20
/// Run arguments  output.txt

//# Standalone source

#include <fstream>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    //# [1.01.11] std::ofstream: An owning output stream with a file buffer. Default output opening
    //# can create or truncate the file. Buffered output may report failure during close even when
    //# insertion appeared successful.
    std::ofstream output{argv[1], std::ios::binary | std::ios::trunc};
    if (!output)
        return 1;
    output << "jobs=4\n";
    output.close();
    return output ? 0 : 1;
}
