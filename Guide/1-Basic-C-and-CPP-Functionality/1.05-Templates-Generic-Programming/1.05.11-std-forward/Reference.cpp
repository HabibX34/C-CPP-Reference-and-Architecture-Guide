//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.11] std::forward
//! ============================================================================
/// Index category: Value Categories and Callables
/// Header / Library: <utility> · C++11 standard library. constexpr since C++14.

//! Signature / Prototype
/// template<class T> constexpr T&& forward(remove_reference_t<T>& t) noexcept;
/// template<class T> constexpr T&& forward(remove_reference_t<T>&& t) noexcept;

//! Definition and cost
/// Preserves the value category represented by the explicitly supplied T through reference
/// collapsing. A named function parameter is an lvalue expression even when its declared type is
/// an rvalue reference.

//! Parameters, return value and failure states
/// Input. Supply the deduced T from a forwarding reference and the parameter to relay.
/// Outcome. Returns a reference with the intended category. The rvalue-input form must not be
/// used to forward an rvalue as an lvalue.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_11
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.11-std-forward/Example.cpp
