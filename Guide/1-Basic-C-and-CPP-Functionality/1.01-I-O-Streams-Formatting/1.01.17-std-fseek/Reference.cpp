//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.17] std::fseek
//! ============================================================================
/// Index category: C File I/O
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// int fseek(FILE* stream, long int offset, int whence);

//! Definition and cost
/// Changes the stream position and clears its EOF indicator on success. Binary streams use byte
/// offsets where supported. For text streams, use an offset of zero or a position previously
/// returned by ftell on that stream with SEEK_SET.

//! Parameters, return value and failure states
/// Input. Pass the open stream, a representable long offset and SEEK_SET, SEEK_CUR or SEEK_END as
/// supported by that stream.
/// Outcome. Returns zero on success and nonzero on failure. Large files can require the
/// platform-specific 64-bit positioning APIs.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_17
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.17-std-fseek/Example.cpp
