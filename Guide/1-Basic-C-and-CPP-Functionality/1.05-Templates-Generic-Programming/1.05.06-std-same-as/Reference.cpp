//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.06] std::same_as
//! ============================================================================
/// Index category: Concepts and Type Traits
/// Header / Library: <concepts> · C++20 standard library

//! Signature / Prototype
/// // The draft uses an exposition-only helper for type identity.
/// template<class T, class U>
/// concept same_as = same_as_impl<T, U> && same_as_impl<U, T>;

//! Definition and cost
/// A concept satisfied only when its types are identical. Its symmetric definition also matters
/// to constraint subsumption during overload ordering.

//! Parameters, return value and failure states
/// Input. Supply the two types, preserving references and cv qualifiers when those distinctions
/// are part of the contract.
/// Outcome. Satisfied for identical types. int and const int are distinct.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_06
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.06-std-same-as/Example.cpp
