//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.14] std::move_only_function
//! ============================================================================
/// Index category: Value Categories and Callables
/// Header / Library: <functional> · C++23 standard library

//! Signature / Prototype
/// template<class... S> class move_only_function;
/// template<class R, class... ArgTypes> class move_only_function<R(ArgTypes...)>;
/// explicit operator bool() const noexcept;
/// R operator()(ArgTypes... args);

//! Definition and cost
/// Type-erases a callable in a move-only wrapper. The specialization can express cv, ref and
/// noexcept properties. The unqualified specialization shown can hold a callable with a move-only
/// capture.

//! Parameters, return value and failure states
/// Input. Provide a target compatible with the selected signature. Establish that the wrapper is
/// nonempty before calling.
/// Outcome. Returns the target's result. Calling an empty wrapper violates its precondition. A
/// target exception can propagate for the shown specialization.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_14
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.14-std-move-only-function/Example.cpp
