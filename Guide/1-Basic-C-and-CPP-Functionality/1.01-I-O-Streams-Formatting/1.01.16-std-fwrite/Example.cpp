//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.16] std::fwrite
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Writes the object representation of consecutive items through a C stream. A complete count can
/// reflect successful buffering. A short count can leave a partial record in the output.
//! Parameters and outcome
/// Input. Supply readable bytes with valid bounds and an open output stream. Encode portable
/// formats explicitly.
/// Outcome. Returns the number of elements successfully written. Check close separately to catch
/// deferred failures.
/// Language  C++20
/// Run arguments  record.bin

//# Standalone source

#include <array>
#include <cstdio>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    std::FILE *out = std::fopen(argv[1], "wb");
    if (!out)
        return 1;
    constexpr std::array<unsigned char, 4> magic{'L', 'O', 'G', 1};
    //# [1.01.16] std::fwrite: Writes the object representation of consecutive items through a C
    //# stream. A complete count can reflect successful buffering. A short count can leave a partial
    //# record in the output.
    const auto n = std::fwrite(magic.data(), 1, magic.size(), out);
    const auto closed = std::fclose(out);
    return n == magic.size() && closed == 0 ? 0 : 1;
}
