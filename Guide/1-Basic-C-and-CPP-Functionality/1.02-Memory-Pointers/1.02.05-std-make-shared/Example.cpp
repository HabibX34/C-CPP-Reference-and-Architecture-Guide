//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.05] std::make_shared
//! ============================================================================
/// <memory> · C++11 standard library. Array overloads were added in C++20.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Constructs an object under shared ownership. Implementations can allocate the object and control
/// block together, and the standard recommends at most one allocation. If allocation is combined,
/// weak observers can retain the allocation after destruction of the object.
//! Parameters and outcome
/// Input. Provide constructor arguments for a non-array or an element count for an array of unknown
/// bound.
/// Outcome. Returns an owning shared_ptr. Allocation and constructor failures propagate. Use the
/// shared_ptr constructor when a custom deleter is required.
/// Language  C++20

//# Standalone source

#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.02.05] std::make_shared: Constructs an object under shared ownership. Implementations can
    //# allocate the object and control block together, and the standard recommends at most one
    //# allocation. If allocation is combined, weak observers can retain the allocation after
    //# destruction of the object.
    auto pixels = std::make_shared<unsigned char[]>(16);
    pixels[5] = 255;
    const auto reader = pixels;
    return reader[0] == 0 && reader[5] == 255 ? 0 : 1;
}
