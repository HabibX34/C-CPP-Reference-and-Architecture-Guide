//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.12] std::construct_at
//! ============================================================================
/// Index category: Object Construction and Alignment
/// Header / Library: <memory> · C++20 standard library

//! Signature / Prototype
/// template<class T, class... Args>
///   constexpr T* construct_at(T* location, Args&&... args);

//! Definition and cost
/// Performs placement construction at a caller-supplied location and returns the pointer to the
/// constructed object. Storage ownership and eventual destruction stay with the caller.

//! Parameters, return value and failure states
/// Input. Provide sufficient, correctly aligned storage and forwarded arguments. For the shown
/// non-array case, construction must be well-formed.
/// Outcome. Returns a pointer to the live object on success. A throwing constructor prevents
/// successful completion. Constant evaluation adds restrictions on the storage.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_12
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.12-std-construct-at/Example.cpp
