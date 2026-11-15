//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.06] std::mutex
//! ============================================================================
/// <mutex> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Provides exclusive ownership for a critical section. A successful lock synchronizes with prior
/// release of the same mutex as specified. A mutex is non-recursive. Its object must outlive all
/// users.
//! Parameters and outcome
/// Input. Lock before accessing protected state. Only the owning thread unlocks. Prefer an RAII
/// guard.
/// Outcome. lock blocks or can throw system_error. try_lock can return false even without another
/// owner.
/// Language  C++20

//# Standalone source

#include <mutex>
#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.06] std::mutex: Provides exclusive ownership for a critical section. A successful lock
    //# synchronizes with prior release of the same mutex as specified. A mutex is non-recursive. Its
    //# object must outlive all users.
    std::mutex guard;
    int jobs = 0;
    auto add = [&] {
        std::lock_guard lock(guard);
        ++jobs;
    };
    std::jthread other(add);
    add();
    other.join();
    return jobs == 2 ? 0 : 1;
}
