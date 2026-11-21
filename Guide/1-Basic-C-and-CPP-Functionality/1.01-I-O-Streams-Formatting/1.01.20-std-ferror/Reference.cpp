//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.20] std::ferror
//! ============================================================================
/// Index category: C File I/O
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// int ferror(FILE* stream);

//! Definition and cost
/// Queries the stream's error indicator. It records a stream error independently of the
/// end-of-file indicator, and testing it does not clear the state.

//! Parameters, return value and failure states
/// Input. Provide a valid FILE* after the operation being checked.
/// Outcome. Returns nonzero if the indicator is set. Use errno only where the failing function
/// specifies it and capture it at the failure site.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_20
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.20-std-ferror/Example.cpp
