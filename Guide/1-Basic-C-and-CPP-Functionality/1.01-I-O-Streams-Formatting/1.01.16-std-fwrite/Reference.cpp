//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.16] std::fwrite
//! ============================================================================
/// Index category: C File I/O
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// size_t fwrite(const void* ptr, size_t size, size_t nmemb, FILE* stream);

//! Definition and cost
/// Writes the object representation of consecutive items through a C stream. A complete count can
/// reflect successful buffering. A short count can leave a partial record in the output.

//! Parameters, return value and failure states
/// Input. Supply readable bytes with valid bounds and an open output stream. Encode portable
/// formats explicitly.
/// Outcome. Returns the number of elements successfully written. Check close separately to catch
/// deferred failures.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_16
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.16-std-fwrite/Example.cpp
