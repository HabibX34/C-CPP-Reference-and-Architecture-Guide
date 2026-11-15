//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.22] std::format
//! ============================================================================
/// Index category: Formatting and Bounded Conversion
/// Header / Library: <format> · C++20 standard library

//! Signature / Prototype
/// template<class... Args>
/// string format(format_string<Args...> fmt, Args&&... args);
/// template<class... Args>
/// string format(const locale& loc, format_string<Args...> fmt, Args&&... args);

//! Definition and cost
/// Builds a string using each argument's formatter. Literal format strings receive compile-time
/// checking in conforming C++20 libraries with the applicable defect resolutions. The result can
/// require allocation.

//! Parameters, return value and failure states
/// Input. Provide format-compatible arguments and optionally a locale. A format string from
/// configuration needs a runtime formatting interface.
/// Outcome. Returns an owning string. Allocation, custom formatters and runtime formatting checks
/// can throw.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_22
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.22-std-format/Example.cpp
