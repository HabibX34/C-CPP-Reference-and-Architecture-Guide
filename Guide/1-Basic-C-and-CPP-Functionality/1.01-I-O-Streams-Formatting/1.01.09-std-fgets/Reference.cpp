//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.09] std::fgets
//! ============================================================================
/// Index category: Console Input
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// char* fgets(char* s, int n, FILE* stream);

//! Definition and cost
/// Reads at most n minus one characters, retaining a newline if it fits, and adds a null
/// terminator on success. A long logical line can arrive in multiple reads. C string consumers
/// cannot distinguish embedded null bytes from terminators without additional framing.

//! Parameters, return value and failure states
/// Input. Supply writable space for n bytes, an open input stream and a practical n of at least
/// two.
/// Outcome. Returns s on success or null on EOF before a character or a read error. After an
/// error, discard the destination contents.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_09
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.09-std-fgets/Example.cpp
