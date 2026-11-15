//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.08] std::scanf
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Scans stdin according to the conversion format and stores results through typed pointers.
/// Unbounded %s can overrun the destination. A numeric conversion whose result cannot be
/// represented in the destination type has undefined behavior.
//! Parameters and outcome
/// Input. Use a trusted literal and exact pointer types. A %7s field needs room for seven
/// characters plus the terminating null.
/// Outcome. Returns the count of assigned fields. Returns EOF if an input failure occurs before the
/// first conversion completes. Zero can indicate a matching failure.
/// Language  C++20
/// Sample stdin bytes  "READY\n"

//# Standalone source

#include <cstdio>
#include <string_view>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    char command[8]{};
    //# [1.01.08] std::scanf: Scans stdin according to the conversion format and stores results
    //# through typed pointers. Unbounded %s can overrun the destination. A numeric conversion whose
    //# result cannot be represented in the destination type has undefined behavior.
    if (std::scanf("%7s", command) != 1)
        return 1;
    return std::string_view{command} == "READY" ? 0 : 2;
}
