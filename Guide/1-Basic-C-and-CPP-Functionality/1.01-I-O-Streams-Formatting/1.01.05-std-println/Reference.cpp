//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.05] std::println
//! ============================================================================
/// Index category: Console Output
/// Header / Library: <print> · C++23 standard library

//! Signature / Prototype
/// template<class... Args>
/// void println(format_string<Args...> fmt, Args&&... args);
/// template<class... Args>
/// void println(FILE* stream, format_string<Args...> fmt, Args&&... args);

//! Definition and cost
/// Writes a formatted record followed by a newline. The selected declarations are the formatted
/// overloads from the C++23 working draft. Buffering remains a property of the output stream and
/// implementation path.

//! Parameters, return value and failure states
/// Input. A typed format plus its arguments. The FILE* form directs the record to the supplied
/// stream.
/// Outcome. Returns void. An output failure can throw system_error. Formatting and allocation
/// failures can propagate.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_05
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.05-std-println/Example.cpp
