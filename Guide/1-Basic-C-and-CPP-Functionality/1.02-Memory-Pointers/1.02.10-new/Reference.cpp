//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.10] new
//! ============================================================================
/// Index category: Object Construction and Alignment
/// Header / Library: C++ core language. <new> declares allocation functions and tags.

//! Signature / Prototype
/// // Selected replaceable global allocation functions
/// void* operator new(std::size_t size);
/// void* operator new(std::size_t size, std::align_val_t alignment);
/// void* operator new(std::size_t size, const std::nothrow_t&) noexcept;

//! Definition and cost
/// A new-expression acquires storage, then initializes an object. The selected allocation
/// function depends on the type, alignment and expression form. A matching deallocation function
/// may be called if initialization throws after allocation.

//! Parameters, return value and failure states
/// Input. Specify a complete object type and valid initializer. new T[n] pairs with delete[].
/// Outcome. A successful expression returns a typed pointer. Ordinary allocation failure throws
/// bad_alloc. The nothrow allocation form can return null and leaves constructor exceptions
/// intact.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_10
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.10-new/Example.cpp
