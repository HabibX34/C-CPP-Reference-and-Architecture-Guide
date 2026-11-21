//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.14] std::align
//! ============================================================================
/// Index category: Object Construction and Alignment
/// Header / Library: <memory> · C++11 standard library

//! Signature / Prototype
/// void* align(size_t alignment, size_t size, void*& ptr, size_t& space);

//! Definition and cost
/// Finds the first aligned address at which size bytes fit in the supplied range. On success, it
/// subtracts the leading padding from space. A caller implementing an arena separately consumes
/// the payload size.

//! Parameters, return value and failure states
/// Input. Use a power-of-two alignment, required size, starting pointer and available byte count.
/// Outcome. Returns the aligned pointer or null. On failure it leaves ptr and space unchanged.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_14
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.14-std-align/Example.cpp
