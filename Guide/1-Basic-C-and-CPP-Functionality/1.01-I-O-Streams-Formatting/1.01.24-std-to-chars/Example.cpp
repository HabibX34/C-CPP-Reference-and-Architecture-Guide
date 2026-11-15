//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.24] std::to_chars
//! ============================================================================
/// <charconv> · C++17 standard library. The shown integer overloads become constexpr in C++23.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Writes a locale-independent numeric representation into the half-open buffer range. The integer
/// example allocates no temporary string. The function does not append a null terminator.
//! Parameters and outcome
/// Input. Supply a valid writable range. For integers, base is between 2 and 36 inclusive.
/// Outcome. On success, ec is value-initialized and ptr points past the output. On insufficient
/// space, ec is errc::value_too_large, ptr equals last and the buffer contents are unspecified.
/// Language  C++20

//# Standalone source

#include <charconv>
#include <string_view>
#include <system_error>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    char bytes[16];
    //# [1.01.24] std::to_chars: Writes a locale-independent numeric representation into the half-open
    //# buffer range. The integer example allocates no temporary string. The function does not append
    //# a null terminator.
    const auto [end, ec] = std::to_chars(bytes, bytes + sizeof bytes, 255, 16);
    if (ec != std::errc{})
        return 1;
    return std::string_view(bytes, end - bytes) == "ff" ? 0 : 2;
}
