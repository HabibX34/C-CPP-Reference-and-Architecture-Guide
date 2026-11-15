//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.11] delete
//! ============================================================================
/// Index category: Object Construction and Alignment
/// Header / Library: C++ core language. <new> declares global deallocation functions.

//! Signature / Prototype
/// void operator delete(void* ptr) noexcept;
/// void operator delete(void* ptr, std::size_t size) noexcept;
/// void operator delete(void* ptr, std::align_val_t alignment) noexcept;

//! Definition and cost
/// A delete-expression ordinarily destroys the object and invokes a matching deallocation
/// function. delete[] is the separate array form. A virtual destructor allows ordinary deletion
/// through an appropriate polymorphic base pointer.

//! Parameters, return value and failure states
/// Input. Use the scalar or array form matching acquisition. Keep an owning RAII handle around
/// allocations that can be followed by exceptions.
/// Outcome. Returns void. Mismatched forms, double deletion and ordinary deletion through an
/// unsuitable base pointer cause undefined behavior.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_11
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.11-delete/Example.cpp
