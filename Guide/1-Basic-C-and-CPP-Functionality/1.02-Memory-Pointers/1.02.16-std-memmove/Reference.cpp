//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.16] std::memmove
//! ============================================================================
/// Index category: Byte Operations and Representation
/// Header / Library: <cstring> · C byte-copy API in the C++ standard library

//! Signature / Prototype
/// void* memmove(void* s1, const void* s2, size_t n);

//! Definition and cost
/// Copies bytes as if through a nonoverlapping temporary buffer. Implementations can choose a
/// copy direction or an optimized routine and need no temporary allocation.

//! Parameters, return value and failure states
/// Input. Provide valid regions of n bytes. The regions may overlap.
/// Outcome. Returns the destination. The operation moves byte representations and supplies no C++
/// move-constructor semantics.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_16
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.16-std-memmove/Example.cpp
