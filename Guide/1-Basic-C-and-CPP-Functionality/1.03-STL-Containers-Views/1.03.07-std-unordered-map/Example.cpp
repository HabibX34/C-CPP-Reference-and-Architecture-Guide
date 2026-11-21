//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.07] std::unordered_map
//! ============================================================================
/// <unordered_map> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Associates keys with values through hashing and buckets. Average lookup is constant time and
/// worst-case lookup is linear. Rehashing invalidates iterators while preserving pointers and
/// references to surviving elements.
//! Parameters and outcome
/// Input. Equivalent keys must hash equally. reserve plans capacity for an element count using the
/// current maximum load factor.
/// Outcome. Lookup can fail normally. Mutation can allocate and throw. Keep deterministic iteration
/// order in a separate representation if required.
/// Language  C++20

//# Standalone source

#include <string>
#include <unordered_map>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.07] std::unordered_map: Associates keys with values through hashing and buckets. Average
    //# lookup is constant time and worst-case lookup is linear. Rehashing invalidates iterators while
    //# preserving pointers and references to surviving elements.
    std::unordered_map<std::string, int> hits;
    hits.reserve(8);
    ++hits["cache"];
    ++hits["cache"];
    return hits.at("cache") == 2 ? 0 : 1;
}
