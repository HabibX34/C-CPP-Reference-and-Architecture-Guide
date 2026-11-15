//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.11] std::forward
//! ============================================================================
/// <utility> · C++11 standard library. constexpr since C++14.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Preserves the value category represented by the explicitly supplied T through reference
/// collapsing. A named function parameter is an lvalue expression even when its declared type is an
/// rvalue reference.
//! Parameters and outcome
/// Input. Supply the deduced T from a forwarding reference and the parameter to relay.
/// Outcome. Returns a reference with the intended category. The rvalue-input form must not be used
/// to forward an rvalue as an lvalue.
/// Language  C++20

//# Standalone source

#include <utility>

constexpr int choose(int &) {
    return 1;
}
constexpr int choose(int &&) {
    return 2;
}

template <class T> constexpr int relay(T &&x) {
    //# [1.05.11] std::forward: Preserves the value category represented by the explicitly supplied T
    //# through reference collapsing. A named function parameter is an lvalue expression even when its
    //# declared type is an rvalue reference.
    return choose(std::forward<T>(x));
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    int saved = 5;
    return relay(saved) == 1 && relay(5) == 2 ? 0 : 1;
}
