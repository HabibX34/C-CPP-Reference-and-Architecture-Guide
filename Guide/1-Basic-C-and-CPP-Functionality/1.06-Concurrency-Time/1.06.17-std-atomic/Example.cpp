//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.17] std::atomic
//! ============================================================================
/// <atomic> · C++11 standard library. wait and notification since C++20.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Provides atomic operations on its value with selected ordering. Atomic operations are not
/// necessarily lock-free. wait repeatedly compares the current value and can block while it equals
/// the old value. A transient value change can go unnoticed.
//! Parameters and outcome
/// Input. Use a valid order for each operation. Publish a changed value before notification. Use a
/// separate design for lifetime and multi-field invariants.
/// Outcome. load returns a value. wait returns when its comparison observes a change. Check
/// lock-free properties where progress guarantees depend on them.
/// Language  C++20

//# Standalone source

#include <atomic>
#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    int record = 0;
    //# [1.06.17] std::atomic: Provides atomic operations on its value with selected ordering. Atomic
    //# operations are not necessarily lock-free. wait repeatedly compares the current value and can
    //# block while it equals the old value. A transient value change can go unnoticed.
    std::atomic<bool> ready{false};
    std::jthread worker([&] {
        record = 27;
        ready.store(true, std::memory_order_release);
        ready.notify_one();
    });
    ready.wait(false, std::memory_order_acquire);
    return record == 27 ? 0 : 1;
}
