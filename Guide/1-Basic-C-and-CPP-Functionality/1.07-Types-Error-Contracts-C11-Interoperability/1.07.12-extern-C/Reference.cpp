//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.12] extern "C"
//! ============================================================================
/// Index category: C Language Boundary
/// Header / Library: C++ core language. Pair with a C-compatible header.

//! Signature / Prototype
/// extern "C" uint32_t ref_increment(uint32_t value);

//! Definition and cost
/// Specifies C language linkage for the relevant C++ declaration. Combined with compatible types
/// and a matching platform ABI, it makes the entry point callable across a C and C++
/// translation-unit boundary.

//! Parameters, return value and failure states
/// Input. Put the shared declaration in a C-compatible header. Use matching targets,
/// architecture, runtime and calling conventions. Contain C++ exceptions within the C++ side of a
/// real interface.
/// Outcome. A compatible C object and C++ caller link to the same entry point. C linkage alone
/// does not standardize structure padding, ownership or dynamic-library visibility.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_12
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.12-extern-C/main.cpp
