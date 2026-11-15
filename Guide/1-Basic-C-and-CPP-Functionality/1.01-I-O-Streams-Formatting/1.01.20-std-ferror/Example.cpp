//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.20] std::ferror
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Queries the stream's error indicator. It records a stream error independently of the end-of-file
/// indicator, and testing it does not clear the state.
//! Parameters and outcome
/// Input. Provide a valid FILE* after the operation being checked.
/// Outcome. Returns nonzero if the indicator is set. Use errno only where the failing function
/// specifies it and capture it at the failure site.
/// Language  C++20
/// Run arguments  payload.bin
/// Fixture  payload.bin with bytes "abc"

//# Standalone source

#include <array>
#include <cstdio>
#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    std::unique_ptr<std::FILE, int (*)(std::FILE *)> input{std::fopen(argv[1], "rb"), &std::fclose};
    if (!input)
        return 1;
    std::array<char, 8> data{};
    const auto n = std::fread(data.data(), 1, data.size(), input.get());
    //# [1.01.20] std::ferror: Queries the stream's error indicator. It records a stream error
    //# independently of the end-of-file indicator, and testing it does not clear the state.
    if (n != data.size() && std::ferror(input.get()))
        return 1;
    return n == 3 && std::feof(input.get()) ? 0 : 2;
}
