//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.17] constinit
//! ============================================================================
/// Index category: Compile-Time Evaluation and Contracts
/// Header / Library: C++20 core language

//! Signature / Prototype
/// constinit int state = 1;

//! Definition and cost
/// Requires a variable with static or thread storage duration to be statically initialized. This
/// can prevent an accidental dependency on dynamic initialization order. It does not make the
/// variable const.

//! Parameters, return value and failure states
/// Input. Apply it to a suitable variable with an initializer that avoids dynamic initialization.
/// Outcome. The variable retains its ordinary type and can remain mutable. An initializer that
/// requires dynamic initialization makes the declaration ill-formed.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_05_17
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.05-Templates-Generic-Programming/1.05.17-constinit/Example.cpp
