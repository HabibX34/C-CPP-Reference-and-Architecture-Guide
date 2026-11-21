//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.01] std::unique_ptr
//! ============================================================================
/// Index category: Smart Pointers
/// Header / Library: <memory> · C++ standard library

//! Signature / Prototype
/// template<class T, class D = default_delete<T>> class unique_ptr;
/// // Selected scalar observers and modifiers in C++20
/// pointer get() const noexcept;
/// pointer release() noexcept;
/// void reset(pointer p = pointer()) noexcept;

//! Definition and cost
/// Owns one pointer with a deleter. Move transfers that ownership. The managed pointer and the
/// deleter determine representation. The array specialization uses array destruction and provides
/// indexing.

//! Parameters, return value and failure states
/// Input. Wrap a pointer only when this instance takes ownership and the deleter matches its
/// acquisition API. Deleters used during cleanup must avoid throwing.
/// Outcome. get borrows. release relinquishes ownership and returns the pointer without invoking
/// the deleter. reset replaces and disposes of the previous object.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_01
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.01-std-unique-ptr/Example.cpp
