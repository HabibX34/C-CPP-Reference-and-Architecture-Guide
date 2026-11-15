//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.07] std::error_code
//! ============================================================================
/// Index category: Errors and Diagnostics
/// Header / Library: <system_error> · C++11 standard library

//! Signature / Prototype
/// error_code(int val, const error_category& cat) noexcept;
/// int value() const noexcept;
/// const error_category& category() const noexcept;
/// explicit operator bool() const noexcept;

//! Definition and cost
/// Pairs an integer status with an error_category. The category gives the status domain and can
/// provide portable condition mapping. Preserve the code and category together in diagnostics.

//! Parameters, return value and failure states
/// Input. Use the category that defines the native status. Capture the value before subsequent
/// native calls can overwrite it.
/// Outcome. The boolean test is true when value() is nonzero. A category-aware comparison can
/// match an error condition.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_07
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.07-std-error-code/Example.cpp
