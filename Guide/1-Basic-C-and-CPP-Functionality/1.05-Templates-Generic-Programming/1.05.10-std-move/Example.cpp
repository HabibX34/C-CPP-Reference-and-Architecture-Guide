//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.10] std::move
//! ============================================================================
/// <utility> · C++11 standard library. constexpr since C++14.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Casts the expression to an rvalue reference to its referred-to type. A subsequent constructor,
/// assignment or overload determines whether any data or ownership moves.
//! Parameters and outcome
/// Input. Pass an object expression that the receiving operation may consume. Const qualification
/// is preserved.
/// Outcome. Returns a reference. After a move operation, respect the source type's specified
/// moved-from state.
/// Language  C++20

//# Standalone source

#include <memory>
#include <utility>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    auto before = std::make_unique<int>(42);
    //# [1.05.10] std::move: Casts the expression to an rvalue reference to its referred-to type. A
    //# subsequent constructor, assignment or overload determines whether any data or ownership moves.
    /// std::move permits ownership transfer; the receiving operation performs the move.
    auto after = std::move(before);
    return !before && after && *after == 42 ? 0 : 1;
}
