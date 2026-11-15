//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.08] std::scanf
//! ============================================================================
/// Index category: Console Input
/// Header / Library: <cstdio> · C standard I/O through the C++ library

//! Signature / Prototype
/// int scanf(const char* format, ...);

//! Definition and cost
/// Scans stdin according to the conversion format and stores results through typed pointers.
/// Unbounded %s can overrun the destination. A numeric conversion whose result cannot be
/// represented in the destination type has undefined behavior.

//! Parameters, return value and failure states
/// Input. Use a trusted literal and exact pointer types. A %7s field needs room for seven
/// characters plus the terminating null.
/// Outcome. Returns the count of assigned fields. Returns EOF if an input failure occurs before
/// the first conversion completes. Zero can indicate a matching failure.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_08
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.08-std-scanf/Example.cpp
