//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.09] std::scoped_lock
//! ============================================================================
/// <mutex> · C++17 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Acquires all supplied mutexes and releases them at scope exit. For multiple mutexes it uses the
/// deadlock-avoidance behavior of std::lock. It does not remove deadlock risks from unrelated locks
/// already held by a caller.
//! Parameters and outcome
/// Input. Pass distinct compatible mutexes that outlive the guard.
/// Outcome. On successful construction it owns the set. If acquisition throws, acquired mutexes are
/// released as required by the locking operation.
/// Language  C++20

//# Standalone source

#include <mutex>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::mutex from_lock, to_lock;
    int from = 4, to = 0;
    {
        //# [1.06.09] std::scoped_lock: Acquires all supplied mutexes and releases them at scope exit. For
        //# multiple mutexes it uses the deadlock-avoidance behavior of std::lock. It does not remove
        //# deadlock risks from unrelated locks already held by a caller.
        std::scoped_lock lock(from_lock, to_lock);
        --from;
        ++to;
    }
    return from == 3 && to == 1 ? 0 : 1;
}
