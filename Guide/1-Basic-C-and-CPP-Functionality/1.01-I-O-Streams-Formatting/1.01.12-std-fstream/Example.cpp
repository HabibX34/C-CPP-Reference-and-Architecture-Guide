//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.12] std::fstream
//! ============================================================================
/// <fstream> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// An owning bidirectional file stream. The underlying file buffer maintains a joint file position.
/// Apply the update-stream sequencing rules when changing direction and clear a recoverable stream
/// state before seeking if needed.
//! Parameters and outcome
/// Input. Specify in and out plus a deliberate create or truncate policy. The default in|out opens
/// an existing file without truncating.
/// Outcome. A failed open, seek, read, write or close sets stream state. Read and write can each
/// fail independently.
/// Language  C++20
/// Run arguments  rw.bin

//# Standalone source

#include <fstream>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    //# [1.01.12] std::fstream: An owning bidirectional file stream. The underlying file buffer
    //# maintains a joint file position. Apply the update-stream sequencing rules when changing
    //# direction and clear a recoverable stream state before seeking if needed.
    std::fstream f{argv[1], std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc};
    if (!f.put('K') || !f.flush() || !f.seekg(0))
        return 1;
    const auto byte = f.get();
    f.close();
    return f && byte == 'K' ? 0 : 1;
}
