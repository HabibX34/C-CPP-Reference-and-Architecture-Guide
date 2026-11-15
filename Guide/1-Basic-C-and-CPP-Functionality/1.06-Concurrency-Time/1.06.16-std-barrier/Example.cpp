//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.16] std::barrier
//! ============================================================================
/// <barrier> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Coordinates reusable phases. Arrivals decrement the phase's expected count. The completion step
/// precedes release of blocked participants, and the next phase uses its own expected count.
//! Parameters and outcome
/// Input. Choose a participant count and a suitable nonthrowing completion function if needed. Use
/// arrive_and_drop when a participant leaves future phases.
/// Outcome. arrive_and_wait contributes and blocks until the phase completes. Every phase must have
/// the intended arrivals or participants can wait indefinitely.
/// Language  C++20

//# Standalone source

#include <barrier>
#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.16] std::barrier: Coordinates reusable phases. Arrivals decrement the phase's expected
    //# count. The completion step precedes release of blocked participants, and the next phase uses
    //# its own expected count.
    std::barrier phase(2);
    int value = 0;
    std::jthread worker([&] {
        value = 11;
        phase.arrive_and_wait();
    });
    phase.arrive_and_wait();
    return value == 11 ? 0 : 1;
}
