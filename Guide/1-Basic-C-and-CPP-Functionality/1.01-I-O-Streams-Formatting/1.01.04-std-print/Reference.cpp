//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.04] std::print
//! ============================================================================
/// Index category: Console Output
/// Header / Library: <print> · C++23 standard library

//! Signature / Prototype
/// template<class... Args>
/// void print(format_string<Args...> fmt, Args&&... args);
/// template<class... Args>
/// void print(FILE* stream, format_string<Args...> fmt, Args&&... args);

//! Definition and cost
/// Formats arguments with the standard formatting machinery and writes to stdout or the specified
/// C stream. The format_string constructor checks a literal against its argument types. The
/// ordinary literal encoding affects the Unicode output path.

//! Parameters, return value and failure states
/// Input. Provide a supported format, its arguments and an open output stream for the FILE*
/// overload.
/// Outcome. Returns void. An output failure can throw system_error. Formatting and allocation can
/// also throw.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_04
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.04-std-print/Example.cpp
