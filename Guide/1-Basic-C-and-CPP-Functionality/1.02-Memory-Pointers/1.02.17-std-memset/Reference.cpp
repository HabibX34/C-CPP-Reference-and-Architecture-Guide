//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.17] std::memset
//! ============================================================================
/// Index category: Byte Operations and Representation
/// Header / Library: <cstring> · C byte-fill API in the C++ standard library

//! Signature / Prototype
/// void* memset(void* s, int c, size_t n);

//! Definition and cost
/// Fills a region with n copies of c converted to unsigned char. It operates on representations
/// and does not perform C++ assignment or arbitrary object initialization. Dead-store elimination
/// can remove an ordinary wipe.

//! Parameters, return value and failure states
/// Input. Supply a writable byte range and the intended byte value.
/// Outcome. Returns the destination. Filling a live nontrivial object or using this call for
/// guaranteed secret erasure requires a different contract.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_17
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.17-std-memset/Example.cpp
