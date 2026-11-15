//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.04] std::make_unique
//! ============================================================================
/// <memory> · C++14 standard library. Selected C++20 declarations.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Allocates and constructs an object under unique ownership. The first declaration applies to
/// non-arrays. The size-taking form is for arrays of unknown bound and value-initializes the
/// elements. Fixed-bound forms are deleted.
//! Parameters and outcome
/// Input. Supply constructor arguments or the runtime element count for T[].
/// Outcome. Returns a unique_ptr with the default deleter. Allocation or construction failures
/// propagate as exceptions.
/// Language  C++20

//# Standalone source

#include <memory>

struct Frame {
    explicit Frame(int n) : index(n) {}
    int index;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.02.04] std::make_unique: Allocates and constructs an object under unique ownership. The
    //# first declaration applies to non-arrays. The size-taking form is for arrays of unknown bound
    //# and value-initializes the elements. Fixed-bound forms are deleted.
    const auto frame = std::make_unique<Frame>(12);
    return frame->index == 12 ? 0 : 1;
}
