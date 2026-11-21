//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.10] std::queue
//! ============================================================================
/// <queue> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A first-in, first-out adaptor. With the default deque, insertion and removal operate at
/// different ends. Concurrent shared access requires synchronization.
//! Parameters and outcome
/// Input. Push values at the back. Require a nonempty queue before front or pop.
/// Outcome. front borrows the earliest element. Copy or move any value you need before popping.
/// Language  C++20

//# Standalone source

#include <queue>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.10] std::queue: A first-in, first-out adaptor. With the default deque, insertion and
    //# removal operate at different ends. Concurrent shared access requires synchronization.
    std::queue<int> pending;
    pending.push(5);
    pending.push(6);
    const int first = pending.front();
    pending.pop();
    return first == 5 && pending.front() == 6 ? 0 : 1;
}
