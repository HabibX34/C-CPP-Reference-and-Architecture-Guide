//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.08] std::realloc
//! ============================================================================
/// <cstdlib> · C allocation API in the C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Changes the size of a C allocation. The result preserves the original prefix up to the lesser
/// size. A successful resize invalidates the original pointer and its interior pointers, even if
/// the returned address has the same numerical value.
//! Parameters and outcome
/// Input. Pass null or a still-owned pointer from the C allocator family and a strictly positive
/// new size. Use it for raw buffers or suitable implicit-lifetime data.
/// Outcome. Null on failure leaves the old allocation intact for a positive size. Capture the
/// result separately before replacing the owner.
/// Language  C++20

//# Standalone source

#include <cstdlib>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    auto *data = static_cast<unsigned char *>(std::malloc(4));
    if (!data)
        return 1;
    data[0] = 42;
    //# [1.02.08] std::realloc: Changes the size of a C allocation. The result preserves the original
    //# prefix up to the lesser size. A successful resize invalidates the original pointer and its
    //# interior pointers, even if the returned address has the same numerical value.
    void *grown = std::realloc(data, 64);
    if (!grown) {
        std::free(data);
        return 1;
    }
    data = static_cast<unsigned char *>(grown);
    const bool preserved = data[0] == 42;
    std::free(data);
    return preserved ? 0 : 2;
}
