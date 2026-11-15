//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.17] std::fseek
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Changes the stream position and clears its EOF indicator on success. Binary streams use byte
/// offsets where supported. For text streams, use an offset of zero or a position previously
/// returned by ftell on that stream with SEEK_SET.
//! Parameters and outcome
/// Input. Pass the open stream, a representable long offset and SEEK_SET, SEEK_CUR or SEEK_END as
/// supported by that stream.
/// Outcome. Returns zero on success and nonzero on failure. Large files can require the
/// platform-specific 64-bit positioning APIs.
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
    //# [1.01.17] std::fseek: Changes the stream position and clears its EOF indicator on success.
    //# Binary streams use byte offsets where supported. For text streams, use an offset of zero or a
    //# position previously returned by ftell on that stream with SEEK_SET.
    if (!f || std::fseek(f.get(), 1L, SEEK_SET) != 0)
        return 1;
    return std::fgetc(f.get()) == 'B' ? 0 : 1;
}
