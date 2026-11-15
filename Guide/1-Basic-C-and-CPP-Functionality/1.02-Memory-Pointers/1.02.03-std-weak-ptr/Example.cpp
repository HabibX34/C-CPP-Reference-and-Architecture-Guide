//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.03] std::weak_ptr
//! ============================================================================
/// <memory> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Observes a shared ownership group without extending the managed object's lifetime. It can break
/// a reference cycle or support an optional subscription. lock tests and acquires a strong owner as
/// one operation.
//! Parameters and outcome
/// Input. Construct from a compatible shared_ptr or weak_ptr.
/// Outcome. lock returns an owning handle if the object is still alive, otherwise an empty handle.
/// An earlier expired check cannot reserve lifetime.
/// Language  C++20

//# Standalone source

#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    auto owner = std::make_shared<int>(7);
    //# [1.02.03] std::weak_ptr: Observes a shared ownership group without extending the managed
    //# object's lifetime. It can break a reference cycle or support an optional subscription. lock
    //# tests and acquires a strong owner as one operation.
    std::weak_ptr<int> observer = owner;
    if (const auto pinned = observer.lock(); !pinned || *pinned != 7)
        return 1;
    owner.reset();
    return observer.lock() ? 1 : 0;
}
