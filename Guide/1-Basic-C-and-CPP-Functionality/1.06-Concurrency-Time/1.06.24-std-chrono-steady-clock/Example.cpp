//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.24] std::chrono::steady_clock
//! ============================================================================
/// <chrono> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Provides a monotonic clock for intervals and deadlines. The epoch is implementation-defined. Its
/// values are suitable for elapsed time calculations within the same clock domain.
//! Parameters and outcome
/// Input. now takes no arguments. Form deadlines in steady_clock::time_point.
/// Outcome. Returns a time point. Subtract compatible time points to obtain a duration.
/// Language  C++20

//# Standalone source

#include <chrono>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.24] std::chrono::steady_clock: Provides a monotonic clock for intervals and deadlines.
    //# The epoch is implementation-defined. Its values are suitable for elapsed time calculations
    //# within the same clock domain.
    const auto start = std::chrono::steady_clock::now();
    const auto end = std::chrono::steady_clock::now();
    return end >= start ? 0 : 1;
}
