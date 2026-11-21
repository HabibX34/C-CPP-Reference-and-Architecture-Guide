//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.25] std::chrono::system_clock
//! ============================================================================
/// <chrono> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Represents wall-clock time. The clock can be adjusted. C++20 sys_time measures time from the
/// Unix epoch excluding leap seconds. Conversion to time_t can lose precision.
//! Parameters and outcome
/// Input. Use now for a wall-clock timestamp. Supply an appropriate representable time point when
/// converting.
/// Outcome. Returns a clock-specific time point or a time_t. Clock adjustments make it unsuitable
/// for monotonic timeout measurement.
/// Language  C++20

//# Standalone source

#include <chrono>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    using namespace std::chrono;
    //# [1.06.25] std::chrono::system_clock: Represents wall-clock time. The clock can be adjusted.
    //# C++20 sys_time measures time from the Unix epoch excluding leap seconds. Conversion to time_t
    //# can lose precision.
    const auto timestamp = system_clock::now();
    const auto day = floor<days>(timestamp);
    return day <= timestamp && timestamp < day + days{1} ? 0 : 1;
}
