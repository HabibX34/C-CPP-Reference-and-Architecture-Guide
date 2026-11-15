//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.12] std::fstream
//! ============================================================================
/// Index category: File Streams
/// Header / Library: <fstream> · C++ standard library

//! Signature / Prototype
/// using fstream = basic_fstream<char>;
/// explicit basic_fstream(const char* s,
///                        ios_base::openmode mode = ios_base::in | ios_base::out);
/// bool is_open() const;
/// void close();

//! Definition and cost
/// An owning bidirectional file stream. The underlying file buffer maintains a joint file
/// position. Apply the update-stream sequencing rules when changing direction and clear a
/// recoverable stream state before seeking if needed.

//! Parameters, return value and failure states
/// Input. Specify in and out plus a deliberate create or truncate policy. The default in|out
/// opens an existing file without truncating.
/// Outcome. A failed open, seek, read, write or close sets stream state. Read and write can each
/// fail independently.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_12
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.12-std-fstream/Example.cpp
