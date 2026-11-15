//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.13] std::FILE
//! ============================================================================
/// Index category: C File I/O
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// // Standardized as an object type. Its representation is unspecified.
/// // File operations receive a FILE*.

//! Definition and cost
/// Represents C stream state, which can include buffering, an orientation, position and error
/// indicators. Obtain pointers from the runtime. Copying an underlying FILE object cannot
/// duplicate the stream contract.

//! Parameters, return value and failure states
/// Input. Pass a valid FILE* to a compatible operation while the stream is open.
/// Outcome. An owning caller closes a stream it opened. stdout, stdin and stderr are
/// runtime-provided streams.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_13
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.13-std-FILE/Example.cpp
