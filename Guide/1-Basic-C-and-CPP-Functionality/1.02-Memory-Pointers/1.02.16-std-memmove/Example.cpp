//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.16] std::memmove
//! ============================================================================
/// <cstring> · C byte-copy API in the C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Copies bytes as if through a nonoverlapping temporary buffer. Implementations can choose a copy
/// direction or an optimized routine and need no temporary allocation.
//! Parameters and outcome
/// Input. Provide valid regions of n bytes. The regions may overlap.
/// Outcome. Returns the destination. The operation moves byte representations and supplies no C++
/// move-constructor semantics.
/// Language  C++20

//# Standalone source

#include <cstring>
#include <string_view>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    char buffer[] = "xxpayload";
    //# [1.02.16] std::memmove: Copies bytes as if through a nonoverlapping temporary buffer.
    //# Implementations can choose a copy direction or an optimized routine and need no temporary
    //# allocation.
    std::memmove(buffer, buffer + 2, sizeof buffer - 2);
    return std::string_view{buffer} == "payload" ? 0 : 1;
}
