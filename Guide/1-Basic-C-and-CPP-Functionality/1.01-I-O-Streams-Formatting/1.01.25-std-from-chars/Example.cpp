//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.25] std::from_chars
//! ============================================================================
/// <charconv> · C++17 standard library. The shown integer overloads become constexpr in C++23.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Parses a number from a bounded range with locale-independent grammar. Integer parsing does not
/// skip leading whitespace, accept a leading plus or consume a hexadecimal 0x prefix.
//! Parameters and outcome
/// Input. Pass [first, last), the result variable and a valid base or floating-point format. Check
/// complete consumption for a whole-record grammar.
/// Outcome. invalid_argument means no matching characters and result_out_of_range means the parsed
/// value does not fit. Both leave value unchanged. A successful prefix can leave unconsumed input.
/// Language  C++20

//# Standalone source

#include <charconv>
#include <string_view>
#include <system_error>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::string_view record = "4096";
    int value{};
    const char *last = record.data() + record.size();
    //# [1.01.25] std::from_chars: Parses a number from a bounded range with locale-independent
    //# grammar. Integer parsing does not skip leading whitespace, accept a leading plus or consume a
    //# hexadecimal 0x prefix.
    const auto [next, ec] = std::from_chars(record.data(), last, value);
    if (ec != std::errc{} || next != last)
        return 1;
    return value == 4096 ? 0 : 2;
}
