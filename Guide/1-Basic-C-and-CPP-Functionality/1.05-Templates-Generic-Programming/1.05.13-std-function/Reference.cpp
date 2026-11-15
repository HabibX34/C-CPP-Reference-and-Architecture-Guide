//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.13] std::function
//! ============================================================================
/// Index category: Value Categories and Callables
/// Header / Library: <functional> · C++11 standard library

//! Signature / Prototype
/// template<class> class function;
/// template<class R, class... ArgTypes> class function<R(ArgTypes...)>;
/// explicit operator bool() const noexcept;
/// R operator()(ArgTypes... args) const;

//! Definition and cost
/// Type-erases a copyable callable behind a fixed function signature. A target can be stored
/// inline or allocated depending on its type and the implementation.

//! Parameters, return value and failure states
/// Input. Supply a copyable compatible target. Keep borrowed captures valid through every
/// invocation.
/// Outcome. Returns R on invocation. An empty wrapper throws bad_function_call. Target exceptions
/// propagate.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_13
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.13-std-function/Example.cpp
