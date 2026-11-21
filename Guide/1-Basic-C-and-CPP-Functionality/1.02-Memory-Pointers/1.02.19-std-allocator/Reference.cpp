//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.19] std::allocator
//! ============================================================================
/// Index category: Allocators and Memory Resources
/// Header / Library: <memory> · C++ standard library

//! Signature / Prototype
/// template<class T> class allocator;
/// [[nodiscard]] constexpr T* allocate(size_t n);
/// constexpr void deallocate(T* p, size_t n);

//! Definition and cost
/// Provides typed storage to standard containers and lower-level callers. In C++20 allocate
/// starts the lifetime of an array object for storage bookkeeping without constructing its
/// elements.

//! Parameters, return value and failure states
/// Input. Allocate n elements of capacity. Pass the corresponding pointer and original count when
/// deallocating.
/// Outcome. Allocation returns storage or throws bad_array_new_length or bad_alloc as specified.
/// Destroy constructed elements before returning storage.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_19
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.19-std-allocator/Example.cpp
