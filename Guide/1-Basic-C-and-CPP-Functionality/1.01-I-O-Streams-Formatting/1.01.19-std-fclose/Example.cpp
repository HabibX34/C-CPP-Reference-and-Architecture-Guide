//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.19] std::fclose
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Flushes pending output and closes the associated file. Even if the close fails, the caller must
/// treat the stream as invalid and surface the failure instead of attempting a second close.
//! Parameters and outcome
/// Input. Pass an open stream that this path owns.
/// Outcome. Returns zero on success or EOF on detected failure. Successful close does not establish
/// crash durability.
/// Language  C++20
/// Run arguments  commit.txt

//# Standalone source

#include <cstdio>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    std::FILE *out = std::fopen(argv[1], "w");
    if (!out)
        return 1;
    const bool wrote = std::fputs("committed\n", out) != EOF;
    //# [1.01.19] std::fclose: Flushes pending output and closes the associated file. Even if the
    //# close fails, the caller must treat the stream as invalid and surface the failure instead of
    //# attempting a second close.
    const bool closed = std::fclose(out) == 0;
    return wrote && closed ? 0 : 1;
}
