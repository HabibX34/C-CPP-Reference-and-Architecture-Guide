//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.02] std::jthread
//! ============================================================================
/// <thread> · C++20 standard library. Use the platform's thread linkage.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Owns a thread and a stop source. Construction supplies a stop_token when the callable is
/// invocable with it. A joinable jthread destructor requests stop and joins. A worker that ignores
/// stop can delay shutdown.
//! Parameters and outcome
/// Input. Provide a worker that handles cancellation at suitable boundaries. Keep borrowed objects
/// alive until joining completes.
/// Outcome. request_stop indicates whether this call won the first stop request. It does not mean
/// the worker already exited.
/// Language  C++20

//# Standalone source

#include <condition_variable>
#include <mutex>
#include <stop_token>
#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::mutex mutex;
    std::condition_variable_any event;
    bool finished = false;
    {
        //# [1.06.02] std::jthread: Owns a thread and a stop source. Construction supplies a stop_token
        //# when the callable is invocable with it. A joinable jthread destructor requests stop and joins.
        //# A worker that ignores stop can delay shutdown.
        std::jthread worker([&](std::stop_token stop) {
            std::unique_lock lock(mutex);
            event.wait(lock, stop, [] { return false; });
            finished = true;
        });
    }
    return finished ? 0 : 1;
}
