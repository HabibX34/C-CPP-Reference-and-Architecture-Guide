//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.20] std::visit
//! ============================================================================
/// <variant> · C++17 standard library. Explicit result type overload since C++20.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Dispatches a callable to the active alternative of each variant. The callable must be valid for
/// all possible alternative combinations and the result must satisfy the selected return contract.
//! Parameters and outcome
/// Input. Supply a visitor and variants. The shown overload supplies the result type R explicitly.
/// Outcome. Returns the invoked result as R. A valueless argument causes bad_variant_access.
/// Visitor exceptions propagate.
/// Language  C++20

//# Standalone source

#include <string_view>
#include <variant>

struct Weight {
    int operator()(int n) const {
        return n;
    }
    int operator()(std::string_view s) const {
        return static_cast<int>(s.size());
    }
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const std::variant<int, std::string_view> value{std::string_view{"job"}};
    //# [1.03.20] std::visit: Dispatches a callable to the active alternative of each variant. The
    //# callable must be valid for all possible alternative combinations and the result must satisfy
    //# the selected return contract.
    return std::visit<int>(Weight{}, value) == 3 ? 0 : 1;
}
