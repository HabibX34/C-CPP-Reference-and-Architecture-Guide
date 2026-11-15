//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.19] std::fclose
//! ============================================================================
/// Index category: C File I/O
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// int fclose(FILE* stream);

//! Definition and cost
/// Flushes pending output and closes the associated file. Even if the close fails, the caller
/// must treat the stream as invalid and surface the failure instead of attempting a second close.

//! Parameters, return value and failure states
/// Input. Pass an open stream that this path owns.
/// Outcome. Returns zero on success or EOF on detected failure. Successful close does not
/// establish crash durability.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_19
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.19-std-fclose/Example.cpp
