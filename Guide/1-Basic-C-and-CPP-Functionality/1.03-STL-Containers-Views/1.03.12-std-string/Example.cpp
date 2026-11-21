//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.12] std::string
//! ============================================================================
/// <string> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Owns a contiguous sequence of characters plus a trailing null. The sequence can contain embedded
/// nulls and can store arbitrary bytes. A small-string representation is an implementation choice.
//! Parameters and outcome
/// Input. Supply the explicit byte length when embedded nulls matter. Use data and size for a
/// bounded byte interface.
/// Outcome. c_str borrows a null-terminated representation. Modifying the owner can invalidate
/// addresses, and C-string consumers stop at the first null.
/// Language  C++20

//# Standalone source

#include <string>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.12] std::string: Owns a contiguous sequence of characters plus a trailing null. The
    //# sequence can contain embedded nulls and can store arbitrary bytes. A small-string
    //# representation is an implementation choice.
    const std::string packet{"A\0B", 3};
    return packet.size() == 3 && packet.data()[2] == 'B' ? 0 : 1;
}
