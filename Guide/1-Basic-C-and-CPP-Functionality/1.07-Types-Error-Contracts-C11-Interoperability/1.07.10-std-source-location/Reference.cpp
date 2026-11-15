//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.10] std::source_location
//! ============================================================================
/// Index category: Errors and Diagnostics
/// Header / Library: <source_location> · C++20 standard library

//! Signature / Prototype
/// static consteval source_location current() noexcept;
/// constexpr uint_least32_t line() const noexcept;
/// constexpr const char* file_name() const noexcept;

//! Definition and cost
/// Captures source metadata, including when a helper uses current() in a default argument. The
/// default-argument form is intended to capture the call site without a wrapper macro.

//! Parameters, return value and failure states
/// Input. Call current or use it as a default argument for a source_location parameter.
/// Outcome. Returns a value object. File and function spelling are implementation-defined. Do not
/// treat build paths as safe public telemetry.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_07_10
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.07-Types-Error-Contracts-C11-Interoperability/1.07.10-std-source-location/Example.cpp
