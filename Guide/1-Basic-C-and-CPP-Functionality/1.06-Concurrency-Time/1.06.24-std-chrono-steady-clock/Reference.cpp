//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.24] std::chrono::steady_clock
//! ============================================================================
/// Index category: Clocks and Units
/// Header / Library: <chrono> · C++11 standard library

//! Signature / Prototype
/// static constexpr bool is_steady = true;
/// static time_point now() noexcept;

//! Definition and cost
/// Provides a monotonic clock for intervals and deadlines. The epoch is implementation-defined.
/// Its values are suitable for elapsed time calculations within the same clock domain.

//! Parameters, return value and failure states
/// Input. now takes no arguments. Form deadlines in steady_clock::time_point.
/// Outcome. Returns a time point. Subtract compatible time points to obtain a duration.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_24
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.24-std-chrono-steady-clock/Example.cpp
