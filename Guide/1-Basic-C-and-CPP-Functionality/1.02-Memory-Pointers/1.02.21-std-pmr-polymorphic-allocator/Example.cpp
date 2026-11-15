//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.21] std::pmr::polymorphic_allocator
//! ============================================================================
/// <memory_resource> · C++17 standard library. Default template argument since C++20.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// An allocator with a borrowed memory_resource pointer. Allocator-aware containers use the same
/// static type even when their allocation policies differ at runtime. A container copy can select
/// the default resource through allocator selection rules.
//! Parameters and outcome
/// Input. Supply a live non-null resource. For typed deallocation, pass the same element count and
/// a resource that compares equal.
/// Outcome. Allocation returns typed storage or throws. Explicitly supply the intended resource
/// when a copied container must use that resource.
/// Language  C++20

//# Standalone source

#include <memory_resource>
#include <vector>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::pmr::monotonic_buffer_resource arena;
    //# [1.02.21] std::pmr::polymorphic_allocator: An allocator with a borrowed memory_resource
    //# pointer. Allocator-aware containers use the same static type even when their allocation
    //# policies differ at runtime. A container copy can select the default resource through allocator
    //# selection rules.
    std::pmr::polymorphic_allocator<int> alloc{&arena};
    std::pmr::vector<int> ids{alloc};
    ids.push_back(5);
    return ids.front() == 5 ? 0 : 1;
}
