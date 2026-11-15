//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.07] std::getline
//! ============================================================================
/// <string> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// An unformatted read into a string. The delimiter is consumed and excluded from the result. The
/// default delimiter is the stream-widened newline. A successfully extracted empty line and an
/// immediate EOF are distinct.
//! Parameters and outcome
/// Input. Supply a source and a writable string. A prior formatted extraction can leave a pending
/// newline. Apply a record-size limit before accumulating arbitrary untrusted input.
/// Outcome. Returns the source stream by reference. EOF sets eofbit. Extracting no characters,
/// including the delimiter, sets failbit.
/// Language  C++20
/// Sample stdin bytes  "one record with spaces\n"

//# Standalone source

#include <iostream>
#include <string>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::string line;
    //# [1.01.07] std::getline: An unformatted read into a string. The delimiter is consumed and
    //# excluded from the result. The default delimiter is the stream-widened newline. A successfully
    //# extracted empty line and an immediate EOF are distinct.
    if (!std::getline(std::cin, line))
        return 1;
    return line == "one record with spaces" ? 0 : 2;
}
