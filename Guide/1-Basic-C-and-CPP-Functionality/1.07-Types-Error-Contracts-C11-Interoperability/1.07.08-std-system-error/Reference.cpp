//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.08] std::system_error
//! ============================================================================
/// Index category: Errors and Diagnostics
/// Header / Library: <system_error> · C++11 standard library

//! Signature / Prototype
/// // Selected members of the runtime_error-derived class
/// system_error(error_code ec, const char* what_arg);
/// const error_code& code() const noexcept;

//! Definition and cost
/// Carries an error_code with explanatory context in an exception. An outer handler can retain
/// the domain and code while deciding whether to retry or report the failure.

//! Parameters, return value and failure states
/// Input. Supply the originating error_code and context. Preserve the original code through
/// translation when callers need it.
/// Outcome. code returns the stored error by const reference. what supplies text for diagnostics.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_08
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.08-std-system-error/Example.cpp
