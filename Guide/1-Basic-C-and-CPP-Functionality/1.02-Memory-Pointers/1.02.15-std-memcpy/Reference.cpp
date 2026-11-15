//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.15] std::memcpy
//! ============================================================================
/// Index category: Byte Operations and Representation
/// Header / Library: <cstring> · C byte-copy API in the C++ standard library

//! Signature / Prototype
/// void* memcpy(void* s1, const void* s2, size_t n);

//! Definition and cost
/// Copies n bytes between nonoverlapping regions. It can copy the object representation of a
/// trivially copyable object. C++20 specifies implicit object creation at the destination in
/// appropriate cases. A byte representation can contain padding and is usually an unsuitable wire
/// format.

//! Parameters, return value and failure states
/// Input. Provide valid readable and writable regions for n bytes. Use memmove when overlap is
/// possible.
/// Outcome. Returns the destination pointer. Overlap or invalid regions violate the contract.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_15
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.15-std-memcpy/Example.cpp
