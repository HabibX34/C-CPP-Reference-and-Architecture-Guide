//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.12] std::invoke
//! ============================================================================
/// <functional> · C++17 standard library. constexpr since C++20.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Applies the standard INVOKE rules to a callable. It can invoke an ordinary callable, a member
/// function pointer or a pointer to a data member.
//! Parameters and outcome
/// Input. Provide a callable and the required arguments. For a member pointer, supply a compatible
/// object, reference wrapper or usable pointer-like argument.
/// Outcome. Returns the invocation result, including reference types when applicable. Its exception
/// specification reflects the invocation.
/// Language  C++20

//# Standalone source

#include <functional>

struct Job {
    int deadline;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    Job job{20};
    //# [1.05.12] std::invoke: Applies the standard INVOKE rules to a callable. It can invoke an
    //# ordinary callable, a member function pointer or a pointer to a data member.
    std::invoke(&Job::deadline, job) = 30;
    return job.deadline == 30 ? 0 : 1;
}
