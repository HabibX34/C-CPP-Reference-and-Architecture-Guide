//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.23] std::snprintf
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Formats into a caller-provided character buffer. With positive n, it writes at most n minus one
/// characters plus a terminator on success, including when the result truncates.
//! Parameters and outcome
/// Input. Supply a buffer and its capacity, a trusted format and matching promoted types. With n
/// equal to zero, s may be null.
/// Outcome. A negative result signals an encoding error. A nonnegative result at least n means the
/// buffer could not hold the complete output. The count excludes the terminator.
/// Language  C++20

//# Standalone source

#include <cstddef>
#include <cstdio>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    char name[32]{};
    //# [1.01.23] std::snprintf: Formats into a caller-provided character buffer. With positive n, it
    //# writes at most n minus one characters plus a terminator on success, including when the result
    //# truncates.
    const int n = std::snprintf(name, sizeof name, "part-%03d", 17);
    if (n < 0 || static_cast<std::size_t>(n) >= sizeof name)
        return 1;
    return n == 8 ? 0 : 2;
}
