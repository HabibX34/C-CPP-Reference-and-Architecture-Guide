//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.14] std::fopen
//! ============================================================================
/// Index category: C File I/O
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// FILE* fopen(const char* filename, const char* mode);

//! Definition and cost
/// Opens a file and attaches a C stream. Mode sets access, update, append and text or binary
/// behavior. The interpretation of a narrow path is platform-specific.

//! Parameters, return value and failure states
/// Input. Pass a null-terminated path and a valid mode such as rb or wb. wb truncates an existing
/// file.
/// Outcome. Returns a FILE* or a null pointer. Close a successfully opened stream once, including
/// on later errors.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_14
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.14-std-fopen/Example.cpp
