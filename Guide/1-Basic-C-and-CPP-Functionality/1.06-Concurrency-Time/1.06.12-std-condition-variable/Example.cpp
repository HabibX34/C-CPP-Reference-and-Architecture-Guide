//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.12] std::condition_variable
//! ============================================================================
/// <condition_variable> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Wait releases the lock and enters a wait atomically with respect to the condition-variable
/// protocol, then reacquires the lock before returning. The predicate overload loops because
/// notifications can arrive before waiting and wakeups can be spurious.
//! Parameters and outcome
/// Input. Pass an owning unique_lock. Protect the predicate state with the same mutex used by
/// waiters.
/// Outcome. The predicate overload returns with the lock held and pred true, or propagates
/// applicable predicate exceptions.
/// Language  C++20

//# Standalone source

#include <condition_variable>
#include <mutex>
#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::mutex mutex;
    //# [1.06.12] std::condition_variable: Wait releases the lock and enters a wait atomically with
    //# respect to the condition-variable protocol, then reacquires the lock before returning. The
    //# predicate overload loops because notifications can arrive before waiting and wakeups can be
    //# spurious.
    std::condition_variable cv;
    bool ready = false;
    std::jthread producer([&] {
        {
            std::lock_guard lock(mutex);
            ready = true;
        }
        cv.notify_one();
    });
    std::unique_lock lock(mutex);
    cv.wait(lock, [&] { return ready; });
    lock.unlock();
    producer.join();
}
