//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07.12] extern "C"
//! ============================================================================
/// C++ core language. Pair with a C-compatible header.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Specifies C language linkage for the relevant C++ declaration. Combined with compatible types
/// and a matching platform ABI, it makes the entry point callable across a C and C++
/// translation-unit boundary.
//! Parameters and outcome
/// Input. Put the shared declaration in a C-compatible header. Use matching targets, architecture,
/// runtime and calling conventions. Contain C++ exceptions within the C++ side of a real interface.
/// Outcome. A compatible C object and C++ caller link to the same entry point. C linkage alone does
/// not standardize structure padding, ownership or dynamic-library visibility.
/// Language  C/C++ header

//# Standalone source

#ifndef CPP_REF_COUNTER_H
#define CPP_REF_COUNTER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint32_t ref_increment(uint32_t value);

#ifdef __cplusplus
}
#endif

#endif
