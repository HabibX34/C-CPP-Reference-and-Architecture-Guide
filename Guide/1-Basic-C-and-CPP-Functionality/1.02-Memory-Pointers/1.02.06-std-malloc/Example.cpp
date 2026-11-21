//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.06] std::malloc
//! ============================================================================
/// <cstdlib> · C allocation API in the C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Acquires uninitialized storage. Its alignment covers objects with fundamental alignment
/// requirements. C++20 can implicitly create suitable implicit-lifetime objects in allocated
/// storage. A nontrivial constructor still needs explicit construction.
//! Parameters and outcome
/// Input. Supply a byte count. Validate products before calling and use an explicit policy for zero
/// bytes.
/// Outcome. Returns a pointer or null on failure. Release with free or resize with realloc. For
/// zero bytes, behavior is implementation-defined within the C contract.
/// Language  C++20

//# Standalone source

#include <cstdlib>
#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::unique_ptr<unsigned char, decltype(&std::free)> bytes{
        //# [1.02.06] std::malloc: Acquires uninitialized storage. Its alignment covers objects with
        //# fundamental alignment requirements. C++20 can implicitly create suitable implicit-lifetime
        //# objects in allocated storage. A nontrivial constructor still needs explicit construction.
        static_cast<unsigned char *>(std::malloc(16)), &std::free};
    if (!bytes)
        return 1;
    bytes.get()[0] = 0x5a;
    return bytes.get()[0] == 0x5a ? 0 : 2;
}
