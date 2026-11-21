//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.05] std::make_shared
//! ============================================================================
/// Index category: Smart Pointers
/// Header / Library: <memory> · C++11 standard library. Array overloads were added in C++20.

//! Signature / Prototype
/// template<class T, class... Args>
///   shared_ptr<T> make_shared(Args&&... args);
/// template<class T> shared_ptr<T> make_shared(size_t N);

//! Definition and cost
/// Constructs an object under shared ownership. Implementations can allocate the object and
/// control block together, and the standard recommends at most one allocation. If allocation is
/// combined, weak observers can retain the allocation after destruction of the object.

//! Parameters, return value and failure states
/// Input. Provide constructor arguments for a non-array or an element count for an array of
/// unknown bound.
/// Outcome. Returns an owning shared_ptr. Allocation and constructor failures propagate. Use the
/// shared_ptr constructor when a custom deleter is required.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_05
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.05-std-make-shared/Example.cpp
