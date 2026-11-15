//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.15] std::fread
//! ============================================================================
/// Index category: C File I/O
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// size_t fread(void* ptr, size_t size, size_t nmemb, FILE* stream);

//! Definition and cost
/// Reads up to nmemb complete objects of size bytes into writable storage. The return is an
/// element count, and an incomplete element has an indeterminate value. With size set to one, the
/// count is a byte count.

//! Parameters, return value and failure states
/// Input. Provide a writable region large enough for the requested count. Validate multiplication
/// when the sizes originate outside the program.
/// Outcome. A short read can mean EOF or an error. Query feof and ferror after a short result
/// when the distinction matters.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_15
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.15-std-fread/Example.cpp
