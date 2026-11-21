//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.02] std::shared_ptr
//! ============================================================================
/// <memory> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Shares an ownership group through a control block. The last strong owner disposes of the managed
/// resource. Weak owners can keep the control block alive. An aliasing shared_ptr can expose a
/// pointer different from the managed pointer.
//! Parameters and outcome
/// Input. Copy an existing shared_ptr to share its ownership group. Independently wrapping an
/// already-owned raw pointer can cause multiple deletions.
/// Outcome. Distinct shared_ptr instances sharing the same group can manage ownership concurrently.
/// The pointed-to data and concurrent mutation of one handle need separate synchronization.
/// Language  C++20

//# Standalone source

#include <memory>

struct Config {
    int workers;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const auto owner = std::make_shared<const Config>(Config{4});
    auto published = owner;
    return published->workers == 4 ? 0 : 1;
}
