//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.07] std::calloc
//! ============================================================================
/// <cstdlib> · C allocation API in the C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Allocates storage for a number of elements and initializes the storage to all-bits-zero.
/// All-bits-zero does not imply a null pointer or zero floating-point value on every
/// implementation.
//! Parameters and outcome
/// Input. Provide the element count and byte size. Validate an external count against the
/// application's memory budget.
/// Outcome. Returns suitable storage or null on failure. Release it with free. Keep zero-size
/// requests outside code that expects usable storage.
/// Language  C++20

//# Standalone source

#include <cstdlib>
#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::unique_ptr<unsigned char, decltype(&std::free)> bytes{
        //# [1.02.07] std::calloc: Allocates storage for a number of elements and initializes the storage
        //# to all-bits-zero. All-bits-zero does not imply a null pointer or zero floating-point value on
        //# every implementation.
        static_cast<unsigned char *>(std::calloc(32, 1)), &std::free};
    if (!bytes)
        return 1;
    return bytes.get()[31] == 0 ? 0 : 2;
}
