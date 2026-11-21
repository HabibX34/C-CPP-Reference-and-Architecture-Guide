//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.04.05] std::back_inserter
//! ============================================================================
/// Index category: Iterator Access and Movement
/// Header / Library: <iterator> · C++ standard library

//! Signature / Prototype
/// template<class Container>
///   constexpr back_insert_iterator<Container> back_inserter(Container& x);

//! Definition and cost
/// Creates an output iterator whose assignments append through push_back. It retains access to
/// the destination container and grows the container as assignments arrive.

//! Parameters, return value and failure states
/// Input. Pass a live container supporting push_back. Pre-reserve capacity when useful. Avoid
/// reading from a source range invalidated by the appends.
/// Outcome. Returns the adaptor. Its later assignments can throw if append allocates or
/// constructs an element unsuccessfully.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_04_05
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.04-Iterators-Algorithms-Numeric-Reductions/1.04.05-std-back-inserter/Example.cpp
