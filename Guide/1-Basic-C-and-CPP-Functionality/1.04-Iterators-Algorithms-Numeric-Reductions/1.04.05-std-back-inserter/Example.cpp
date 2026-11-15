//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.05] std::back_inserter
//! ============================================================================
/// <iterator> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Creates an output iterator whose assignments append through push_back. It retains access to the
/// destination container and grows the container as assignments arrive.
//! Parameters and outcome
/// Input. Pass a live container supporting push_back. Pre-reserve capacity when useful. Avoid
/// reading from a source range invalidated by the appends.
/// Outcome. Returns the adaptor. Its later assignments can throw if append allocates or constructs
/// an element unsuccessfully.
/// Language  C++20

//# Standalone source

#include <algorithm>
#include <array>
#include <iterator>
#include <vector>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array input{1, 2, 3};
    std::vector<int> output;
    output.reserve(input.size());
    //# [1.04.05] std::back_inserter: Creates an output iterator whose assignments append through
    //# push_back. It retains access to the destination container and grows the container as
    //# assignments arrive.
    std::copy(input.begin(), input.end(), std::back_inserter(output));
    return output == std::vector<int>{1, 2, 3} ? 0 : 1;
}
