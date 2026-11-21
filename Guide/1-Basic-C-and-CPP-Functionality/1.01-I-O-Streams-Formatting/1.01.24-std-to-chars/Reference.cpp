//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.24] std::to_chars
//! ============================================================================
/// Index category: Formatting and Bounded Conversion
/// Header / Library: <charconv> · C++17 standard library. The shown integer overloads become
/// constexpr in C++23.

//! Signature / Prototype
/// to_chars_result to_chars(char* first, char* last, int value, int base = 10);
/// to_chars_result to_chars(char* first, char* last, double value,
///                          chars_format fmt, int precision);

//! Definition and cost
/// Writes a locale-independent numeric representation into the half-open buffer range. The
/// integer example allocates no temporary string. The function does not append a null terminator.

//! Parameters, return value and failure states
/// Input. Supply a valid writable range. For integers, base is between 2 and 36 inclusive.
/// Outcome. On success, ec is value-initialized and ptr points past the output. On insufficient
/// space, ec is errc::value_too_large, ptr equals last and the buffer contents are unspecified.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_24
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.24-std-to-chars/Example.cpp
