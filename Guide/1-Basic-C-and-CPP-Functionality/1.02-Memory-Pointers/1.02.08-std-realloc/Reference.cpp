//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.08] std::realloc
//! ============================================================================
/// Index category: Raw Memory C-API
/// Header / Library: <cstdlib> · C allocation API in the C++ standard library

//! Signature / Prototype
/// void* realloc(void* ptr, size_t size);

//! Definition and cost
/// Changes the size of a C allocation. The result preserves the original prefix up to the lesser
/// size. A successful resize invalidates the original pointer and its interior pointers, even if
/// the returned address has the same numerical value.

//! Parameters, return value and failure states
/// Input. Pass null or a still-owned pointer from the C allocator family and a strictly positive
/// new size. Use it for raw buffers or suitable implicit-lifetime data.
/// Outcome. Null on failure leaves the old allocation intact for a positive size. Capture the
/// result separately before replacing the owner.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_08
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.08-std-realloc/Example.cpp
