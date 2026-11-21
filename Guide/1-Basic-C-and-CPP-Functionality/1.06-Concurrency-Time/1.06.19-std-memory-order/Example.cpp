//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.19] std::memory_order
//! ============================================================================
/// <atomic> · C++11 standard library. Scoped enumeration in C++20.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Selects ordering for atomic operations. A release store can synchronize with an acquire load
/// that reads the published value or a qualifying release sequence. Sequential consistency also
/// imposes a total order on sequentially consistent operations under the standard's rules.
//! Parameters and outcome
/// Input. Use a supported order for the operation. A release store and an acquire load form a
/// publication protocol when the acquire observes the release.
/// Outcome. The selected order changes synchronization guarantees. Relaxed access provides
/// atomicity and per-object modification order without ordinary cross-object publication.
/// Language  C++20

//# Standalone source

#include <atomic>
#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::atomic<unsigned> events{0};
    std::jthread first([&] { events.fetch_add(1, std::memory_order_relaxed); });
    events.fetch_add(1, std::memory_order_relaxed);
    first.join();
    return events.load(std::memory_order_relaxed) == 2 ? 0 : 1;
}
