//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.21] std::fflush
//! ============================================================================
/// Index category: C File I/O
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// int fflush(FILE* stream);

//! Definition and cost
/// Delivers unwritten output to the host environment. A null argument flushes all streams for
/// which the operation is defined. ISO C does not define fflush on an input stream, or on an
/// update stream whose last operation was input.

//! Parameters, return value and failure states
/// Input. Provide an output stream, a suitable update stream or null.
/// Outcome. Returns zero or EOF. An output flush is separate from OS-specific durability
/// guarantees.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_21
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.21-std-fflush/Example.cpp
