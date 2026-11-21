//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.07] std::integral
//! ============================================================================
/// Index category: Concepts and Type Traits
/// Header / Library: <concepts> · C++20 standard library

//! Signature / Prototype
/// template<class T> concept integral = is_integral_v<T>;

//! Definition and cost
/// Constrains a type to the standard integral category. The category includes bool and character
/// types. Domain constraints can refine it further.

//! Parameters, return value and failure states
/// Input. Supply a type. Remove reference qualification first when testing the referred-to value
/// type.
/// Outcome. Satisfied for integral types, including cv-qualified integral types. References and
/// enumeration types do not meet the concept.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_07
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.07-std-integral/Example.cpp
