//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.05] std::map
//! ============================================================================
/// <map> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// An ordered key-value container with unique keys under comparator equivalence. The standard
/// guarantees logarithmic lookup. It does not require a particular tree representation.
//! Parameters and outcome
/// Input. Supply a strict weak ordering. Use find for a lookup that does not insert. operator[] can
/// insert a missing key with a value-initialized mapped object.
/// Outcome. find returns end on absence. Erase invalidates references and iterators to the erased
/// elements.
/// Language  C++20

//# Standalone source

#include <map>
#include <string>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.03.05] std::map: An ordered key-value container with unique keys under comparator
    //# equivalence. The standard guarantees logarithmic lookup. It does not require a particular tree
    //# representation.
    const std::map<std::string, int> ports{{"local", 8080}};
    const auto it = ports.find("local");
    return it != ports.end() && it->second == 8080 ? 0 : 1;
}
