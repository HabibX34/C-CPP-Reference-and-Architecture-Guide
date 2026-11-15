//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.18] std::optional
//! ============================================================================
/// <optional> · C++17 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Contains either one live T in its own storage or an empty state. The wrapper's storage is part
/// of the optional object. A contained T can allocate independently.
//! Parameters and outcome
/// Input. Construct an engaged optional with a value or produce an empty result to represent
/// ordinary absence.
/// Outcome. has_value tests the state. value throws bad_optional_access when empty. Dereference
/// requires an engaged state.
/// Language  C++20

//# Standalone source

#include <optional>
#include <string_view>

//# [1.03.18] std::optional: Contains either one live T in its own storage or an empty state. The
//# wrapper's storage is part of the optional object. A contained T can allocate independently.
std::optional<int> command_code(std::string_view s) {
    if (s == "run")
        return 1;
    return std::nullopt;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const auto code = command_code("run");
    return code && *code == 1 && !command_code("other") ? 0 : 1;
}
