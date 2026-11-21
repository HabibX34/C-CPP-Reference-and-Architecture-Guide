//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.10] std::ifstream
//! ============================================================================
/// <fstream> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// An owning input stream with a file buffer. Opening adds input mode. Its destructor releases the
/// file, and a read can fail independently of whether the file opened successfully.
//! Parameters and outcome
/// Input. Supply a path and the intended mode. Use binary mode for exact bytes. A filesystem::path
/// is useful for native path encoding.
/// Outcome. Test the stream after opening and reading. is_open() only indicates that a file is
/// associated with the buffer.
/// Language  C++20
/// Run arguments  input.txt
/// Fixture  input.txt with bytes "jobs=4\n"

//# Standalone source

#include <fstream>
#include <string>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    //# [1.01.10] std::ifstream: An owning input stream with a file buffer. Opening adds input mode.
    //# Its destructor releases the file, and a read can fail independently of whether the file opened
    //# successfully.
    std::ifstream input{argv[1]};
    std::string line;
    return std::getline(input, line) && line == "jobs=4" ? 0 : 1;
}
