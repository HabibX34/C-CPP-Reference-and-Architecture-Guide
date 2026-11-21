//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.13] std::condition_variable_any
//! ============================================================================
/// <condition_variable> · C++11 standard library. Stop-aware overload since C++20.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A condition variable that works with a broader lock interface. The selected overload also
/// observes stop state. It repeatedly evaluates the predicate and can return when cancellation
/// occurs before it becomes true.
//! Parameters and outcome
/// Input. Pass an owning lock, a stop token and a predicate that inspects protected state.
/// Outcome. Returns the final predicate result, which can be true even when stop was requested. The
/// lock is held again on normal return.
/// Language  C++20

//# Standalone source

#include <condition_variable>
#include <mutex>
#include <stop_token>
#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::mutex mutex;
    //# [1.06.13] std::condition_variable_any: A condition variable that works with a broader lock
    //# interface. The selected overload also observes stop state. It repeatedly evaluates the
    //# predicate and can return when cancellation occurs before it becomes true.
    std::condition_variable_any cv;
    bool ready = true;
    std::jthread worker([&](std::stop_token token) {
        std::unique_lock lock(mutex);
        ready = cv.wait(lock, token, [] { return false; });
    });
    worker.request_stop();
    worker.join();
    return ready ? 1 : 0;
}
