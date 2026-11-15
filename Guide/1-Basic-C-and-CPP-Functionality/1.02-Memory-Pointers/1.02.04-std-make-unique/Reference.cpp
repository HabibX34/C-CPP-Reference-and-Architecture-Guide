//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.04] std::make_unique
//! ============================================================================
/// Index category: Smart Pointers
/// Header / Library: <memory> · C++14 standard library. Selected C++20 declarations.

//! Signature / Prototype
/// template<class T, class... Args>
///   unique_ptr<T> make_unique(Args&&... args);
/// template<class T> unique_ptr<T> make_unique(size_t n);

//! Definition and cost
/// Allocates and constructs an object under unique ownership. The first declaration applies to
/// non-arrays. The size-taking form is for arrays of unknown bound and value-initializes the
/// elements. Fixed-bound forms are deleted.

//! Parameters, return value and failure states
/// Input. Supply constructor arguments or the runtime element count for T[].
/// Outcome. Returns a unique_ptr with the default deleter. Allocation or construction failures
/// propagate as exceptions.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_04
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.04-std-make-unique/Example.cpp
