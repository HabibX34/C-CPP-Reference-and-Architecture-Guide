//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.26] std::chrono::duration
//! ============================================================================
/// Index category: Clocks and Units
/// Header / Library: <chrono> · C++11 standard library

//! Signature / Prototype
/// template<class Rep, class Period = ratio<1>> class duration;
/// constexpr rep count() const;

//! Definition and cost
/// Stores a count of ticks. The Period is a compile-time ratio of seconds per tick. Arithmetic
/// and conversions use the representation type and can overflow or truncate.

//! Parameters, return value and failure states
/// Input. Choose units and a representation that can hold the range. Use duration_cast for an
/// explicit conversion with precision loss.
/// Outcome. count returns the raw tick count in this duration's unit. Converting to integer units
/// can discard fractional ticks.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_26
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.26-std-chrono-duration/Example.cpp
