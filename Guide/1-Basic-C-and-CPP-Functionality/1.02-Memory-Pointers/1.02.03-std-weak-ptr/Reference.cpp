//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.03] std::weak_ptr
//! ============================================================================
/// Index category: Smart Pointers
/// Header / Library: <memory> · C++ standard library

//! Signature / Prototype
/// template<class T> class weak_ptr;
/// template<class Y> weak_ptr(const shared_ptr<Y>& r) noexcept;
/// bool expired() const noexcept;
/// shared_ptr<T> lock() const noexcept;

//! Definition and cost
/// Observes a shared ownership group without extending the managed object's lifetime. It can
/// break a reference cycle or support an optional subscription. lock tests and acquires a strong
/// owner as one operation.

//! Parameters, return value and failure states
/// Input. Construct from a compatible shared_ptr or weak_ptr.
/// Outcome. lock returns an owning handle if the object is still alive, otherwise an empty
/// handle. An earlier expired check cannot reserve lifetime.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_03
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.03-std-weak-ptr/Example.cpp
