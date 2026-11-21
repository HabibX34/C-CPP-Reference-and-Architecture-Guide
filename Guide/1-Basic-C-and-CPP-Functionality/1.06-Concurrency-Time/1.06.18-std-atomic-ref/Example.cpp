//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.18] std::atomic_ref
//! ============================================================================
/// <atomic> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Applies atomic operations to a separate object. That object must meet required_alignment and
/// outlive every referencing atomic_ref. While atomic_ref instances refer to it, access it through
/// atomic_ref instances.
//! Parameters and outcome
/// Input. Bind to an appropriately aligned object of a supported trivially copyable type. Keep the
/// object in stable storage.
/// Outcome. Provides atomic operations without changing the object's declared type. Lock-free
/// status depends on the type and implementation.
/// Language  C++20

//# Standalone source

#include <atomic>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.18] std::atomic_ref: Applies atomic operations to a separate object. That object must
    //# meet required_alignment and outlive every referencing atomic_ref. While atomic_ref instances
    //# refer to it, access it through atomic_ref instances.
    alignas(std::atomic_ref<int>::required_alignment) int count = 0;
    {
        std::atomic_ref<int> published(count);
        published.fetch_add(1, std::memory_order_relaxed);
    }
    return count == 1 ? 0 : 1;
}
