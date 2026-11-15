//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.25] std::from_chars
//! ============================================================================
/// Index category: Formatting and Bounded Conversion
/// Header / Library: <charconv> · C++17 standard library. The shown integer overloads become
/// constexpr in C++23.

//! Signature / Prototype
/// from_chars_result from_chars(const char* first, const char* last,
///                              int& value, int base = 10);
/// from_chars_result from_chars(const char* first, const char* last,
///                              double& value, chars_format fmt = chars_format::general);

//! Definition and cost
/// Parses a number from a bounded range with locale-independent grammar. Integer parsing does not
/// skip leading whitespace, accept a leading plus or consume a hexadecimal 0x prefix.

//! Parameters, return value and failure states
/// Input. Pass [first, last), the result variable and a valid base or floating-point format.
/// Check complete consumption for a whole-record grammar.
/// Outcome. invalid_argument means no matching characters and result_out_of_range means the
/// parsed value does not fit. Both leave value unchanged. A successful prefix can leave
/// unconsumed input.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_25
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.25-std-from-chars/Example.cpp
