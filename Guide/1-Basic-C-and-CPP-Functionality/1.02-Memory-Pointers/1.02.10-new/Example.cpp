//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.10] new
//! ============================================================================
/// C++ core language. <new> declares allocation functions and tags.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A new-expression acquires storage, then initializes an object. The selected allocation function
/// depends on the type, alignment and expression form. A matching deallocation function may be
/// called if initialization throws after allocation.
//! Parameters and outcome
/// Input. Specify a complete object type and valid initializer. new T[n] pairs with delete[].
/// Outcome. A successful expression returns a typed pointer. Ordinary allocation failure throws
/// bad_alloc. The nothrow allocation form can return null and leaves constructor exceptions intact.
/// Language  C++20

//# Standalone source

#include <memory>

struct Sample {
    int id;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.02.10] new: A new-expression acquires storage, then initializes an object. The selected
    //# allocation function depends on the type, alignment and expression form. A matching
    //# deallocation function may be called if initialization throws after allocation.
    std::unique_ptr<Sample> sample{new Sample{81}};
    return sample->id == 81 ? 0 : 1;
}
