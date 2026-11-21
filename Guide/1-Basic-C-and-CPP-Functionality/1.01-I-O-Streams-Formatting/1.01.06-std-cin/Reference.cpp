//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.06] std::cin
//! ============================================================================
/// Index category: Console Input
/// Header / Library: <iostream> · C++ standard library

//! Signature / Prototype
/// extern istream cin;

//! Definition and cost
/// The standard input stream is associated with stdin. Formatted extraction uses locale and
/// stream state. cin starts tied to cout, so input may flush pending output. Failed extraction
/// can leave later reads blocked by failbit until state and input are handled.

//! Parameters, return value and failure states
/// Input. Pass a writable destination to operator>>. The character extraction below skips leading
/// whitespace by default.
/// Outcome. The returned stream reference indicates extraction failure. Distinguish EOF from an
/// invalid record if retry behavior depends on it.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_06
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.06-std-cin/Example.cpp
