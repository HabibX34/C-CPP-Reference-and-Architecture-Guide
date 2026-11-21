//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.02] Class templates
//! ============================================================================
/// C++ core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Defines a family of types. Types and non-type template parameters can affect member layout and
/// overloads. Distinct arguments can produce distinct types.
//! Parameters and outcome
/// Input. Provide template arguments that meet the parameter constraints. A constant template
/// argument must satisfy the relevant language rules.
/// Outcome. Specializing the template names a type. Instantiation can fail if a required definition
/// is ill-formed.
/// Language  C++20

//# Standalone source

#include <array>
#include <cstddef>

template <class T, auto Capacity> struct FixedBuffer {
    static_assert(Capacity > 0);
    std::array<T, static_cast<std::size_t>(Capacity)> values{};
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    FixedBuffer<int, 4> buffer;
    return buffer.values.size() == 4 && buffer.values[0] == 0 ? 0 : 1;
}
