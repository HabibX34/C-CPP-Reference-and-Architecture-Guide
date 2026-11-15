//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.01] std::thread
//! ============================================================================
/// <thread> · C++11 standard library. Use the platform's thread linkage.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Starts a thread of execution and owns its association with the C++ handle. Callable and argument
/// values are prepared for the new thread. An exception escaping the thread function invokes
/// terminate.
//! Parameters and outcome
/// Input. Pass a callable and its arguments. Use a deliberate borrowing mechanism, and keep
/// borrowed state alive through join.
/// Outcome. Construction and join can throw system_error. Destruction of a joinable thread invokes
/// terminate.
/// Language  C++20

//# Standalone source

#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    int result = 0;
    //# [1.06.01] std::thread: Starts a thread of execution and owns its association with the C++
    //# handle. Callable and argument values are prepared for the new thread. An exception escaping
    //# the thread function invokes terminate.
    std::thread worker([&result] { result = 42; });
    worker.join();
    return result == 42 ? 0 : 1;
}
