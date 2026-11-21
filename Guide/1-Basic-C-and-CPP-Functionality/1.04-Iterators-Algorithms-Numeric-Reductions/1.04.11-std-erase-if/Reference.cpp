//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.11] std::erase_if
//! ============================================================================
/// Index category: Sorting Searching and Transforming
/// Header / Library: <vector> · C++20 standard library. Other containers declare their own
/// overloads.

//! Signature / Prototype
/// template<class T, class Allocator, class Predicate>
///   constexpr typename vector<T, Allocator>::size_type
///     erase_if(vector<T, Allocator>& c, Predicate pred);

//! Definition and cost
/// Removes the vector elements for which the predicate is true, compacts survivors and shrinks
/// the size. The vector overload has linear complexity and preserves the order of surviving
/// elements.

//! Parameters, return value and failure states
/// Input. Pass a mutable vector and a predicate valid for its elements. The predicate must not
/// mutate the examined element.
/// Outcome. Returns the number erased. Do not retain affected iterators or assume a
/// still-addressable position represents the same logical element.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_11
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.11-std-erase-if/Example.cpp
