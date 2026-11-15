//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.10] std::move
//! ============================================================================
/// Index category: Value Categories and Callables
/// Header / Library: <utility> · C++11 standard library. constexpr since C++14.

//! Signature / Prototype
/// template<class T>
///   constexpr remove_reference_t<T>&& move(T&& t) noexcept;

//! Definition and cost
/// Casts the expression to an rvalue reference to its referred-to type. A subsequent constructor,
/// assignment or overload determines whether any data or ownership moves.

//! Parameters, return value and failure states
/// Input. Pass an object expression that the receiving operation may consume. Const qualification
/// is preserved.
/// Outcome. Returns a reference. After a move operation, respect the source type's specified
/// moved-from state.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_10
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.10-std-move/Example.cpp
