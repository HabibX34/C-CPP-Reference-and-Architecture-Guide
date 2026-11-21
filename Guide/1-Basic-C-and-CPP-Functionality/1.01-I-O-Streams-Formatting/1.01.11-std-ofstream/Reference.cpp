//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.11] std::ofstream
//! ============================================================================
/// Index category: File Streams
/// Header / Library: <fstream> · C++ standard library

//! Signature / Prototype
/// using ofstream = basic_ofstream<char>;
/// explicit basic_ofstream(const char* s, ios_base::openmode mode = ios_base::out);
/// bool is_open() const;
/// void close();

//! Definition and cost
/// An owning output stream with a file buffer. Default output opening can create or truncate the
/// file. Buffered output may report failure during close even when insertion appeared successful.

//! Parameters, return value and failure states
/// Input. Choose truncation or append intentionally. Use an explicit scratch destination for this
/// example.
/// Outcome. Test after open, write and explicit close if success matters. A flush or close is not
/// a durability barrier.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_11
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.11-std-ofstream/Example.cpp
