//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.20] std::pmr::memory_resource
//! ============================================================================
/// <memory_resource> · C++17 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A runtime-polymorphic allocator interface. Public byte-based operations delegate to
/// resource-specific virtual hooks. Two resources compare equal when each can release compatible
/// storage allocated by the other.
//! Parameters and outcome
/// Input. Pass bytes and a power-of-two alignment. Deallocate with a compatible resource and the
/// allocation's original byte and alignment values.
/// Outcome. Allocation returns storage or throws. Clients that borrow the resource must release
/// their allocations before the resource dies.
/// Language  C++20

//# Standalone source

#include <cstddef>
#include <memory_resource>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    auto &resource = *std::pmr::new_delete_resource();
    constexpr auto alignment = alignof(std::max_align_t);
    void *storage = resource.allocate(64, alignment);
    resource.deallocate(storage, 64, alignment);
}
