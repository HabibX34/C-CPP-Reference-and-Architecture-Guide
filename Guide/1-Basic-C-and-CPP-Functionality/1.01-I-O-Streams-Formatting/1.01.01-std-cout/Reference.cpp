//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.01] std::cout
//! ============================================================================
/// Index category: Console Output
/// Header / Library: <iostream> · C++ standard library

//! Signature / Prototype
/// extern ostream cout;

//! Definition and cost
/// The standard output stream is associated with stdout. Formatted insertion uses its stream
/// buffer, formatting flags and locale. A newline and a flush are distinct operations. A flush
/// only advances data through the stream layer.

//! Parameters, return value and failure states
/// Input. Insert values through operator<<. Chain operations through the returned ostream
/// reference.
/// Outcome. Inspect the stream state after output. An enabled exception mask can turn state
/// changes into ios_base::failure.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_01
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.01-std-cout/Example.cpp
