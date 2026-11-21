//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.01] std::array
//! ============================================================================
/// Index category: Sequence Containers
/// Header / Library: <array> · C++11 standard library

//! Signature / Prototype
/// template<class T, size_t N> struct array;
/// constexpr T* data() noexcept;
/// constexpr const T* data() const noexcept;
/// constexpr size_type size() const noexcept;

//! Definition and cost
/// An aggregate with a compile-time extent and contiguous element storage. Elements belong
/// directly to the object. Copy and assignment work element by element.

//! Parameters, return value and failure states
/// Input. Supply element type T and extent N. Use value initialization when elements must start
/// initialized.
/// Outcome. size returns N. at checks bounds and can throw out_of_range. Indexing, front and back
/// require a valid element.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_01
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.01-std-array/Example.cpp
