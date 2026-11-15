//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.13] std::string_view
//! ============================================================================
/// <string_view> · C++17 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Borrows a character range without owning or copying its storage. A substring view need not end
/// at a null terminator. Passing or returning a view does not extend its source's lifetime.
//! Parameters and outcome
/// Input. Provide a valid character range that outlives every access. Use the length-taking
/// overload when the source is not a C string.
/// Outcome. data and size describe the range. The shown constructor borrows bytes and leaves
/// ownership with the caller.
/// Language  C++20

//# Standalone source

#include <string>
#include <string_view>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const std::string record = "key=value";
    //# [1.03.13] std::string_view: Borrows a character range without owning or copying its storage. A
    //# substring view need not end at a null terminator. Passing or returning a view does not extend
    //# its source's lifetime.
    const std::string_view key{record.data(), 3};
    return key == "key" ? 0 : 1;
}
