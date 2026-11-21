//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.10] std::ifstream
//! ============================================================================
/// Index category: File Streams
/// Header / Library: <fstream> · C++ standard library

//! Signature / Prototype
/// using ifstream = basic_ifstream<char>;
/// explicit basic_ifstream(const char* s, ios_base::openmode mode = ios_base::in);
/// bool is_open() const;
/// void close();

//! Definition and cost
/// An owning input stream with a file buffer. Opening adds input mode. Its destructor releases
/// the file, and a read can fail independently of whether the file opened successfully.

//! Parameters, return value and failure states
/// Input. Supply a path and the intended mode. Use binary mode for exact bytes. A
/// filesystem::path is useful for native path encoding.
/// Outcome. Test the stream after opening and reading. is_open() only indicates that a file is
/// associated with the buffer.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_10
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.10-std-ifstream/Example.cpp
