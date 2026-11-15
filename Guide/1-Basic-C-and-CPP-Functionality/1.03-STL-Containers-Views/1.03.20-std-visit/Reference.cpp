//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.20] std::visit
//! ============================================================================
/// Index category: Optional Values, Alternatives and Errors
/// Header / Library: <variant> · C++17 standard library. Explicit result type overload since
/// C++20.

//! Signature / Prototype
/// template<class R, class Visitor, class... Variants>
///   constexpr R visit(Visitor&& vis, Variants&&... vars);

//! Definition and cost
/// Dispatches a callable to the active alternative of each variant. The callable must be valid
/// for all possible alternative combinations and the result must satisfy the selected return
/// contract.

//! Parameters, return value and failure states
/// Input. Supply a visitor and variants. The shown overload supplies the result type R
/// explicitly.
/// Outcome. Returns the invoked result as R. A valueless argument causes bad_variant_access.
/// Visitor exceptions propagate.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_20
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.20-std-visit/Example.cpp
