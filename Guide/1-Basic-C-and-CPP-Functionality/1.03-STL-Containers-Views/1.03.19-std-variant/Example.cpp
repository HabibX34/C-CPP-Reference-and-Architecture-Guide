//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.19] std::variant
//! ============================================================================
/// <variant> · C++17 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Owns a tagged alternative in its own storage. Some throwing operations that change alternatives
/// can leave it valueless. Assignment and visitation obey the requirements of the selected
/// alternatives.
//! Parameters and outcome
/// Input. Supply alternative types and a value or explicit in-place alternative selection.
/// Outcome. index returns the active alternative or variant_npos if valueless. Use a checked access
/// or visit when the tag is not already established.
/// Language  C++20

//# Standalone source

#include <string>
#include <variant>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.19] std::variant: Owns a tagged alternative in its own storage. Some throwing operations
    //# that change alternatives can leave it valueless. Assignment and visitation obey the
    //# requirements of the selected alternatives.
    using Event = std::variant<int, std::string>;
    const Event event{std::in_place_index<1>, "shutdown"};
    const auto *message = std::get_if<std::string>(&event);
    return event.index() == 1 && message && *message == "shutdown" ? 0 : 1;
}
