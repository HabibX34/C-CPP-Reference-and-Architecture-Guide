//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.09] std::free
//! ============================================================================
/// <cstdlib> · C allocation API in the C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Returns a C allocation to the allocator. It has no effect for a null pointer. The lifetime of
/// objects in the released storage ends and aliases become invalid.
//! Parameters and outcome
/// Input. Pass the original allocation pointer or null. Interior pointers and pointers from new
/// violate the allocator contract.
/// Outcome. Returns void. Double-free, invalid deallocation and use after deallocation have
/// undefined behavior.
/// Language  C++20

//# Standalone source

#include <cstdlib>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    void *storage = std::malloc(64);
    if (!storage)
        return 1;
    //# [1.02.09] std::free: Returns a C allocation to the allocator. It has no effect for a null
    //# pointer. The lifetime of objects in the released storage ends and aliases become invalid.
    std::free(storage);
    storage = nullptr;
    return storage ? 2 : 0;
}
