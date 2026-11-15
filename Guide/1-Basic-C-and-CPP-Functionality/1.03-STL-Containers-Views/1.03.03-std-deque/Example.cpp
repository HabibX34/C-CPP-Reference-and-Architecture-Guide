//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.03] std::deque
//! ============================================================================
/// <deque> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A double-ended sequence with random access. Constant-time end insertion can invalidate iterators
/// while preserving references to existing elements. Middle insertion can invalidate both.
//! Parameters and outcome
/// Input. Insert elements at either end. Use front or pop_front only when nonempty.
/// Outcome. Provides indexed access without a contiguous buffer guarantee. Allocation and element
/// construction can throw.
/// Language  C++20

//# Standalone source

#include <deque>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.03] std::deque: A double-ended sequence with random access. Constant-time end insertion
    //# can invalidate iterators while preserving references to existing elements. Middle insertion
    //# can invalidate both.
    std::deque<int> jobs{2, 3};
    jobs.push_front(1);
    jobs.push_back(4);
    if (jobs.front() != 1)
        return 1;
    jobs.pop_front();
    return jobs[1] == 3 && jobs.back() == 4 ? 0 : 1;
}
