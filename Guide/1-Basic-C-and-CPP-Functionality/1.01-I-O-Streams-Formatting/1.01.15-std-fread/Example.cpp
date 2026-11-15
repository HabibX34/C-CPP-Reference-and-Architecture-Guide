//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.15] std::fread
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Reads up to nmemb complete objects of size bytes into writable storage. The return is an element
/// count, and an incomplete element has an indeterminate value. With size set to one, the count is
/// a byte count.
//! Parameters and outcome
/// Input. Provide a writable region large enough for the requested count. Validate multiplication
/// when the sizes originate outside the program.
/// Outcome. A short read can mean EOF or an error. Query feof and ferror after a short result when
/// the distinction matters.
/// Language  C++20
/// Run arguments  header.bin
/// Fixture  header.bin with bytes "LOG1"

//# Standalone source

#include <array>
#include <cstdio>
#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    std::unique_ptr<std::FILE, int (*)(std::FILE *)> file{std::fopen(argv[1], "rb"), &std::fclose};
    if (!file)
        return 1;
    std::array<char, 4> header{};
    //# [1.01.15] std::fread: Reads up to nmemb complete objects of size bytes into writable storage.
    //# The return is an element count, and an incomplete element has an indeterminate value. With
    //# size set to one, the count is a byte count.
    const auto n = std::fread(header.data(), 1, header.size(), file.get());
    return n == header.size() && header == std::array{'L', 'O', 'G', '1'} ? 0 : 1;
}
