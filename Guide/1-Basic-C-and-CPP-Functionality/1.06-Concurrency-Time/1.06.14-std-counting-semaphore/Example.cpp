//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.14] std::counting_semaphore
//! ============================================================================
/// <semaphore> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Controls admission through a nonnegative permit count. acquire waits for and consumes a permit.
/// release adds permits and can wake waiters. A permit is separate from exclusive thread ownership
/// of a mutex.
//! Parameters and outcome
/// Input. Set a valid initial count. Keep release within the semaphore's max and pair it with the
/// intended acquisitions.
/// Outcome. try_acquire can fail spuriously. acquire can block. Resource acquisition failure can be
/// reported through the specified synchronization error contract.
/// Language  C++20

//# Standalone source

#include <semaphore>
#include <thread>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.14] std::counting_semaphore: Controls admission through a nonnegative permit count.
    //# acquire waits for and consumes a permit. release adds permits and can wake waiters. A permit
    //# is separate from exclusive thread ownership of a mutex.
    std::counting_semaphore<1> gate(0);
    int packet = 0;
    std::jthread writer([&] {
        packet = 13;
        gate.release();
    });
    gate.acquire();
    return packet == 13 ? 0 : 1;
}
