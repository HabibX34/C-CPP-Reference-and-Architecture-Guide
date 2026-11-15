//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.12] std::construct_at
//! ============================================================================
/// <memory> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Performs placement construction at a caller-supplied location and returns the pointer to the
/// constructed object. Storage ownership and eventual destruction stay with the caller.
//! Parameters and outcome
/// Input. Provide sufficient, correctly aligned storage and forwarded arguments. For the shown
/// non-array case, construction must be well-formed.
/// Outcome. Returns a pointer to the live object on success. A throwing constructor prevents
/// successful completion. Constant evaluation adds restrictions on the storage.
/// Language  C++20

//# Standalone source

#include <cstddef>
#include <memory>

struct Header {
    explicit Header(int v) : version(v) {}
    int version;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    alignas(Header) std::byte storage[sizeof(Header)];
    //# [1.02.12] std::construct_at: Performs placement construction at a caller-supplied location and
    //# returns the pointer to the constructed object. Storage ownership and eventual destruction stay
    //# with the caller.
    auto *header = std::construct_at(reinterpret_cast<Header *>(storage), 3);
    const bool valid = header->version == 3;
    std::destroy_at(header);
    return valid ? 0 : 1;
}
