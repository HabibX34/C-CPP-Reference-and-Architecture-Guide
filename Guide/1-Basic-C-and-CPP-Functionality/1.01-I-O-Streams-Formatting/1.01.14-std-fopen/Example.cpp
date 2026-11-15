//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.14] std::fopen
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Opens a file and attaches a C stream. Mode sets access, update, append and text or binary
/// behavior. The interpretation of a narrow path is platform-specific.
//! Parameters and outcome
/// Input. Pass a null-terminated path and a valid mode such as rb or wb. wb truncates an existing
/// file.
/// Outcome. Returns a FILE* or a null pointer. Close a successfully opened stream once, including
/// on later errors.
/// Language  C++20
/// Run arguments  magic.bin
/// Fixture  magic.bin with bytes "Q"

//# Standalone source

#include <cstdio>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    //# [1.01.14] std::fopen: Opens a file and attaches a C stream. Mode sets access, update, append
    //# and text or binary behavior. The interpretation of a narrow path is platform-specific.
    std::FILE *file = std::fopen(argv[1], "rb");
    if (!file)
        return 1;
    const int byte = std::fgetc(file);
    const int close_result = std::fclose(file);
    return byte == 'Q' && close_result == 0 ? 0 : 1;
}
