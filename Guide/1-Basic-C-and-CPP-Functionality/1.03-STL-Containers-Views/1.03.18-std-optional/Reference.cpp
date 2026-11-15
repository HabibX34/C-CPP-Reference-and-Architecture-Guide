//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.18] std::optional
//! ============================================================================
/// Index category: Optional Values, Alternatives and Errors
/// Header / Library: <optional> · C++17 standard library

//! Signature / Prototype
/// template<class T> class optional;
/// constexpr bool has_value() const noexcept;
/// constexpr T& value() &;

//! Definition and cost
/// Contains either one live T in its own storage or an empty state. The wrapper's storage is part
/// of the optional object. A contained T can allocate independently.

//! Parameters, return value and failure states
/// Input. Construct an engaged optional with a value or produce an empty result to represent
/// ordinary absence.
/// Outcome. has_value tests the state. value throws bad_optional_access when empty. Dereference
/// requires an engaged state.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_18
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.18-std-optional/Example.cpp
