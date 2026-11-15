//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.08] std::unique_lock
//! ============================================================================
/// <mutex> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A movable exclusive-lock handle with ownership state. It supports deferred acquisition, manual
/// unlock and the unlock-and-relock protocol used by condition_variable.
//! Parameters and outcome
/// Input. Provide a live compatible mutex. Use defer_lock when acquisition will happen later.
/// Outcome. owns_lock reports whether the handle owns the lock. The destructor unlocks only while
/// owning it.
/// Language  C++20

//# Standalone source

#include <mutex>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::mutex mutex;
    //# [1.06.08] std::unique_lock: A movable exclusive-lock handle with ownership state. It supports
    //# deferred acquisition, manual unlock and the unlock-and-relock protocol used by
    //# condition_variable.
    std::unique_lock lock(mutex, std::defer_lock);
    if (lock.owns_lock())
        return 1;
    lock.lock();
    if (!lock.owns_lock())
        return 1;
    lock.unlock();
    return lock.owns_lock() ? 1 : 0;
}
