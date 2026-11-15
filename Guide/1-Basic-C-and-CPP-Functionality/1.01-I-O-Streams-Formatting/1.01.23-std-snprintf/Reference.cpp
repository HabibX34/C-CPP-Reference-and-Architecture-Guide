//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.23] std::snprintf
//! ============================================================================
/// Index category: Formatting and Bounded Conversion
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// int snprintf(char* s, size_t n, const char* format, ...);

//! Definition and cost
/// Formats into a caller-provided character buffer. With positive n, it writes at most n minus
/// one characters plus a terminator on success, including when the result truncates.

//! Parameters, return value and failure states
/// Input. Supply a buffer and its capacity, a trusted format and matching promoted types. With n
/// equal to zero, s may be null.
/// Outcome. A negative result signals an encoding error. A nonnegative result at least n means
/// the buffer could not hold the complete output. The count excludes the terminator.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_23
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.23-std-snprintf/Example.cpp
