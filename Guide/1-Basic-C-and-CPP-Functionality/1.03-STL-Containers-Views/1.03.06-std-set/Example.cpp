//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.06] std::set
//! ============================================================================
/// <set> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Stores one value per equivalence class in sorted order. Equivalence derives from the comparator,
/// which can differ from operator==. The value serves as the key and is immutable through the set
/// iterator.
//! Parameters and outcome
/// Input. Supply a strict weak ordering. insert copies the value in the shown overload.
/// Outcome. Returns the location and whether insertion happened. Allocation and comparison can
/// throw.
/// Language  C++20

//# Standalone source

#include <set>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.06] std::set: Stores one value per equivalence class in sorted order. Equivalence
    //# derives from the comparator, which can differ from operator==. The value serves as the key and
    //# is immutable through the set iterator.
    std::set<int> seen;
    const int frame = 9;
    const auto first = seen.insert(frame);
    const auto duplicate = seen.insert(frame);
    return first.second && !duplicate.second && seen.size() == 1 ? 0 : 1;
}
