//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.07] std::ranges::sort
//! ============================================================================
/// <algorithm> · C++20 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Sorts a range in place using a comparator and optional projection. The standard specifies the
/// call through an algorithm function object. A pointer-to-member projection can choose a field
/// without a handwritten comparator.
//! Parameters and outcome
/// Input. Pass a sortable random-access range. The projected comparison must satisfy strict weak
/// ordering.
/// Outcome. Returns the end iterator when the result can safely borrow from the range, otherwise
/// ranges::dangling.
/// Language  C++20

//# Standalone source

#include <algorithm>
#include <array>

struct Job {
    int id;
    int deadline;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    std::array jobs{Job{1, 40}, Job{2, 10}, Job{3, 20}};
    //# [1.04.07] std::ranges::sort: Sorts a range in place using a comparator and optional
    //# projection. The standard specifies the call through an algorithm function object. A
    //# pointer-to-member projection can choose a field without a handwritten comparator.
    std::ranges::sort(jobs, {}, &Job::deadline);
    return jobs[0].id == 2 && jobs[2].id == 1 ? 0 : 1;
}
