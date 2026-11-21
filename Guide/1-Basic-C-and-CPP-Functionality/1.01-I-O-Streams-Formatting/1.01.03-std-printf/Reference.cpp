//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.03] std::printf
//! ============================================================================
/// Index category: Console Output
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// int printf(const char* format, ...);

//! Definition and cost
/// Formats promoted variadic arguments and writes to stdout. The conversion specifiers determine
/// how the callee interprets each argument. A mismatched argument type or an untrusted format
/// string can cause undefined behavior.

//! Parameters, return value and failure states
/// Input. Use a format string whose conversions match the promoted argument types. Use %zu for
/// size_t.
/// Outcome. Returns the number of characters transmitted, or a negative value on an output or
/// encoding error.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_03
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.03-std-printf/Example.cpp
