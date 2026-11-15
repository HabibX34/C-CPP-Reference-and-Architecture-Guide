//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.15] std::latch
//! ============================================================================
/// <latch> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Coordinates one countdown to zero. A successful wait at zero observes work published through the
/// latch's synchronization. The count cannot reset for a second phase.
//! Parameters and outcome
/// Input. Provide an initial count in range and do not decrement by more than the remaining count.
/// Outcome. wait blocks until zero. try_wait may return false spuriously.
/// Language  C++20

//# Standalone source

#include <latch>
#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.15] std::latch: Coordinates one countdown to zero. A successful wait at zero observes
    //# work published through the latch's synchronization. The count cannot reset for a second phase.
    std::latch ready(1);
    int result = 0;
    std::jthread worker([&] {
        result = 6;
        ready.count_down();
    });
    ready.wait();
    return result == 6 ? 0 : 1;
}
