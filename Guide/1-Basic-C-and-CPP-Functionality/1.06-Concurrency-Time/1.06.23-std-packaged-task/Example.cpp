//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.23] std::packaged_task
//! ============================================================================
/// <future> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Wraps a callable and its shared result state. Invoking the wrapper executes the callable in the
/// calling thread and stores its return value or exception. The caller chooses when and where to
/// schedule it.
//! Parameters and outcome
/// Input. Construct from a compatible callable, obtain the future once and invoke the associated
/// task once.
/// Outcome. The invocation wrapper returns void. The future delivers the outcome. Misuse of the
/// task state can throw future_error.
/// Language  C++20

//# Standalone source

#include <future>
#include <thread>
#include <utility>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.23] std::packaged_task: Wraps a callable and its shared result state. Invoking the
    //# wrapper executes the callable in the calling thread and stores its return value or exception.
    //# The caller chooses when and where to schedule it.
    std::packaged_task<int(int)> task([](int n) { return 3 * n; });
    auto result = task.get_future();
    /// std::move permits ownership transfer; the receiving operation performs the move.
    std::jthread worker(std::move(task), 4);
    return result.get() == 12 ? 0 : 1;
}
