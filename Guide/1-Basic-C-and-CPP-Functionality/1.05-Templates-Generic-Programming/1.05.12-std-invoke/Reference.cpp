//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.12] std::invoke
//! ============================================================================
/// Index category: Value Categories and Callables
/// Header / Library: <functional> · C++17 standard library. constexpr since C++20.

//! Signature / Prototype
/// template<class F, class... Args>
///   constexpr invoke_result_t<F, Args...> invoke(F&& f, Args&&... args)
///     noexcept(is_nothrow_invocable_v<F, Args...>);

//! Definition and cost
/// Applies the standard INVOKE rules to a callable. It can invoke an ordinary callable, a member
/// function pointer or a pointer to a data member.

//! Parameters, return value and failure states
/// Input. Provide a callable and the required arguments. For a member pointer, supply a
/// compatible object, reference wrapper or usable pointer-like argument.
/// Outcome. Returns the invocation result, including reference types when applicable. Its
/// exception specification reflects the invocation.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_12
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.12-std-invoke/Example.cpp
