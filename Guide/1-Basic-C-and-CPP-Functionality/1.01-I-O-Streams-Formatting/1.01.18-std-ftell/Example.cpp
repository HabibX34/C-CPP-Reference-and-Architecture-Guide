//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.18] std::ftell
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Obtains the stream's position indicator. For text streams, the value is useful as an opaque
/// cookie for a later seek. For binary streams, it describes the offset in characters from the
/// beginning where representable.
//! Parameters and outcome
/// Input. Pass an open stream that supports positioning.
/// Outcome. Returns the position or -1L on failure. The standard specifies a positive errno value
/// on failure.
/// Language  C++20
/// Run arguments  record.bin
/// Fixture  record.bin with bytes "AB"

//# Standalone source

#include <cstdio>
#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    std::unique_ptr<std::FILE, int (*)(std::FILE *)> f{std::fopen(argv[1], "rb"), &std::fclose};
    if (!f || std::fgetc(f.get()) == EOF)
        return 1;
    //# [1.01.18] std::ftell: Obtains the stream's position indicator. For text streams, the value is
    //# useful as an opaque cookie for a later seek. For binary streams, it describes the offset in
    //# characters from the beginning where representable.
    return std::ftell(f.get()) == 1L ? 0 : 1;
}
