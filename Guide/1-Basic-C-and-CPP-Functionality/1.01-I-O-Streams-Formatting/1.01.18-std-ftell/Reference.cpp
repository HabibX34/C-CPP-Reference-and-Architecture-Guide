//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.18] std::ftell
//! ============================================================================
/// Index category: C File I/O
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// long int ftell(FILE* stream);

//! Definition and cost
/// Obtains the stream's position indicator. For text streams, the value is useful as an opaque
/// cookie for a later seek. For binary streams, it describes the offset in characters from the
/// beginning where representable.

//! Parameters, return value and failure states
/// Input. Pass an open stream that supports positioning.
/// Outcome. Returns the position or -1L on failure. The standard specifies a positive errno value
/// on failure.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_18
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.18-std-ftell/Example.cpp
