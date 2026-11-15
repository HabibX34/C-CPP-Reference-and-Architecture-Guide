//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.09] std::fgets
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Reads at most n minus one characters, retaining a newline if it fits, and adds a null terminator
/// on success. A long logical line can arrive in multiple reads. C string consumers cannot
/// distinguish embedded null bytes from terminators without additional framing.
//! Parameters and outcome
/// Input. Supply writable space for n bytes, an open input stream and a practical n of at least
/// two.
/// Outcome. Returns s on success or null on EOF before a character or a read error. After an error,
/// discard the destination contents.
/// Language  C++20
/// Sample stdin bytes  "ping\n"

//# Standalone source

#include <cstdio>
#include <string_view>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    char record[32]{};
    //# [1.01.09] std::fgets: Reads at most n minus one characters, retaining a newline if it fits,
    //# and adds a null terminator on success. A long logical line can arrive in multiple reads. C
    //# string consumers cannot distinguish embedded null bytes from terminators without additional
    //# framing.
    if (!std::fgets(record, sizeof record, stdin))
        return 1;
    return std::string_view{record} == "ping\n" ? 0 : 2;
}
