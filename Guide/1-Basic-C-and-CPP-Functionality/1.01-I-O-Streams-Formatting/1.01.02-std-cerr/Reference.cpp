//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.02] std::cerr
//! ============================================================================
/// Index category: Console Output
/// Header / Library: <iostream> · C++ standard library

//! Signature / Prototype
/// extern ostream cerr;

//! Definition and cost
/// The standard diagnostic stream is associated with stderr. Its initial unitbuf flag requests a
/// flush after each formatted operation, and it is initially tied to cout. Frequent small
/// diagnostic writes can therefore add latency.

//! Parameters, return value and failure states
/// Input. Insert diagnostic fields using the same formatted interface as cout.
/// Outcome. The ostream state reports failures. Coordinate writes if complete messages from
/// different threads must stay intact.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_02
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.02-std-cerr/Example.cpp
