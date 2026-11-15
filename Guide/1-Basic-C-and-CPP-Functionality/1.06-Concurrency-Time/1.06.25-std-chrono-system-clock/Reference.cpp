//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.25] std::chrono::system_clock
//! ============================================================================
/// Index category: Clocks and Units
/// Header / Library: <chrono> · C++11 standard library

//! Signature / Prototype
/// static time_point now() noexcept;
/// static time_t to_time_t(const time_point& t) noexcept;
/// static time_point from_time_t(time_t t) noexcept;

//! Definition and cost
/// Represents wall-clock time. The clock can be adjusted. C++20 sys_time measures time from the
/// Unix epoch excluding leap seconds. Conversion to time_t can lose precision.

//! Parameters, return value and failure states
/// Input. Use now for a wall-clock timestamp. Supply an appropriate representable time point when
/// converting.
/// Outcome. Returns a clock-specific time point or a time_t. Clock adjustments make it unsuitable
/// for monotonic timeout measurement.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_25
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.25-std-chrono-system-clock/Example.cpp
