//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.07] std::calloc
//! ============================================================================
/// Index category: Raw Memory C-API
/// Header / Library: <cstdlib> · C allocation API in the C++ standard library

//! Signature / Prototype
/// void* calloc(size_t nmemb, size_t size);

//! Definition and cost
/// Allocates storage for a number of elements and initializes the storage to all-bits-zero.
/// All-bits-zero does not imply a null pointer or zero floating-point value on every
/// implementation.

//! Parameters, return value and failure states
/// Input. Provide the element count and byte size. Validate an external count against the
/// application's memory budget.
/// Outcome. Returns suitable storage or null on failure. Release it with free. Keep zero-size
/// requests outside code that expects usable storage.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_07
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.07-std-calloc/Example.cpp
