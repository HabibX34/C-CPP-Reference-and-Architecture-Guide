//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.06] std::errc
//! ============================================================================
/// Index category: Errors and Diagnostics
/// Header / Library: <system_error> · C++11 standard library. Also used by <charconv>.

//! Signature / Prototype
/// // Scoped enum. Selected names in the error constants synopsis:
/// // errc::invalid_argument, errc::result_out_of_range, errc::permission_denied
/// error_condition make_error_condition(errc e) noexcept;

//! Definition and cost
/// Names portable conditions corresponding to POSIX-style error categories. The numeric values
/// are tied to the corresponding platform macros. An error code's category determines how it maps
/// to a condition.

//! Parameters, return value and failure states
/// Input. Use the named enumerator and its category conversion. For <charconv>, compare the
/// returned enum value directly.
/// Outcome. A comparison can report a portable condition for a native error. Raw integer equality
/// alone loses category information.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_06
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.06-std-errc/Example.cpp
