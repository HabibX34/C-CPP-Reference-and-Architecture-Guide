//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.08] std::ranges::find_if
//! ============================================================================
/// <algorithm> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Scans an input range until the predicate accepts a projected element. The scan performs at most
/// one predicate application per position.
//! Parameters and outcome
/// Input. Pass a compatible predicate and optional projection. Keep an owning range alive to use
/// its returned iterator.
/// Outcome. Returns the first match or the end iterator when borrowing is possible, otherwise
/// ranges::dangling.
/// Language  C++20

//# Standalone source

#include <algorithm>
#include <array>

struct Job {
    int id;
    bool ready;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    constexpr std::array jobs{Job{1, false}, Job{2, true}};
    //# [1.04.08] std::ranges::find_if: Scans an input range until the predicate accepts a projected
    //# element. The scan performs at most one predicate application per position.
    const auto it = std::ranges::find_if(jobs, [](bool b) { return b; }, &Job::ready);
    return it != jobs.end() && it->id == 2 ? 0 : 1;
}
