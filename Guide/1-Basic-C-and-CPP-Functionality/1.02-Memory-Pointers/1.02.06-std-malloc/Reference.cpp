//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.06] std::malloc
//! ============================================================================
/// Index category: Raw Memory C-API
/// Header / Library: <cstdlib> · C allocation API in the C++ standard library

//! Signature / Prototype
/// void* malloc(size_t size);

//! Definition and cost
/// Acquires uninitialized storage. Its alignment covers objects with fundamental alignment
/// requirements. C++20 can implicitly create suitable implicit-lifetime objects in allocated
/// storage. A nontrivial constructor still needs explicit construction.

//! Parameters, return value and failure states
/// Input. Supply a byte count. Validate products before calling and use an explicit policy for
/// zero bytes.
/// Outcome. Returns a pointer or null on failure. Release with free or resize with realloc. For
/// zero bytes, behavior is implementation-defined within the C contract.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_06
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.06-std-malloc/Example.cpp
