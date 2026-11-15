//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.13] std::destroy_at
//! ============================================================================
/// <memory> · C++17 standard library. constexpr and array support in C++20.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Destroys an object at the supplied address. C++20 recursively destroys array elements. It leaves
/// storage available for a later construction or for release by the storage owner.
//! Parameters and outcome
/// Input. Pass a pointer to a live object of the appropriate type.
/// Outcome. Returns void. Use the pointer as a pointer to storage after lifetime ends, observing
/// lifetime and aliasing rules before access.
/// Language  C++20

//# Standalone source

#include <cstddef>
#include <memory>

struct Reservation {
    explicit Reservation(bool &v) : active(v) {
        active = true;
    }
    ~Reservation() {
        active = false;
    }
    bool &active;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    bool active = false;
    alignas(Reservation) std::byte memory[sizeof(Reservation)];
    auto *r = std::construct_at(reinterpret_cast<Reservation *>(memory), active);
    //# [1.02.13] std::destroy_at: Destroys an object at the supplied address. C++20 recursively
    //# destroys array elements. It leaves storage available for a later construction or for release
    //# by the storage owner.
    std::destroy_at(r);
    return active ? 1 : 0;
}
