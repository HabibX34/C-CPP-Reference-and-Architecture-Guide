//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.13] std::destroy_at
//! ============================================================================
/// Index category: Object Construction and Alignment
/// Header / Library: <memory> · C++17 standard library. constexpr and array support in C++20.

//! Signature / Prototype
/// template<class T> constexpr void destroy_at(T* location);

//! Definition and cost
/// Destroys an object at the supplied address. C++20 recursively destroys array elements. It
/// leaves storage available for a later construction or for release by the storage owner.

//! Parameters, return value and failure states
/// Input. Pass a pointer to a live object of the appropriate type.
/// Outcome. Returns void. Use the pointer as a pointer to storage after lifetime ends, observing
/// lifetime and aliasing rules before access.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_13
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.13-std-destroy-at/Example.cpp
