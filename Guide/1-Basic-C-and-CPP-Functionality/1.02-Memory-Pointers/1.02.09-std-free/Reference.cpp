//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.09] std::free
//! ============================================================================
/// Index category: Raw Memory C-API
/// Header / Library: <cstdlib> · C allocation API in the C++ standard library

//! Signature / Prototype
/// void free(void* ptr);

//! Definition and cost
/// Returns a C allocation to the allocator. It has no effect for a null pointer. The lifetime of
/// objects in the released storage ends and aliases become invalid.

//! Parameters, return value and failure states
/// Input. Pass the original allocation pointer or null. Interior pointers and pointers from new
/// violate the allocator contract.
/// Outcome. Returns void. Double-free, invalid deallocation and use after deallocation have
/// undefined behavior.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_09
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.09-std-free/Example.cpp
