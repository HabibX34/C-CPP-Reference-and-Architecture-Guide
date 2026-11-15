//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.19] std::allocator
//! ============================================================================
/// <memory> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Provides typed storage to standard containers and lower-level callers. In C++20 allocate starts
/// the lifetime of an array object for storage bookkeeping without constructing its elements.
//! Parameters and outcome
/// Input. Allocate n elements of capacity. Pass the corresponding pointer and original count when
/// deallocating.
/// Outcome. Allocation returns storage or throws bad_array_new_length or bad_alloc as specified.
/// Destroy constructed elements before returning storage.
/// Language  C++20

//# Standalone source

#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.02.19] std::allocator: Provides typed storage to standard containers and lower-level
    //# callers. In C++20 allocate starts the lifetime of an array object for storage bookkeeping
    //# without constructing its elements.
    std::allocator<int> allocator;
    int *storage = allocator.allocate(2);
    std::construct_at(storage, 17);
    const bool valid = *storage == 17;
    std::destroy_at(storage);
    allocator.deallocate(storage, 2);
    return valid ? 0 : 1;
}
