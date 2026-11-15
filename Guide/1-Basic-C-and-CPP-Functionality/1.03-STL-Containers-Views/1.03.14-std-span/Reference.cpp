//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.14] std::span
//! ============================================================================
/// Index category: Text and Borrowed Ranges
/// Header / Library: <span> · C++20 standard library

//! Signature / Prototype
/// template<class ElementType, size_t Extent = dynamic_extent> class span;
/// constexpr pointer data() const noexcept;
/// constexpr size_type size() const noexcept;
/// constexpr size_type size_bytes() const noexcept;

//! Definition and cost
/// Borrows contiguous elements. A fixed extent records size in the type and a dynamic extent
/// carries it at runtime. Neither form extends object lifetime or provides general C++20 bounds
/// checks.

//! Parameters, return value and failure states
/// Input. Supply compatible live contiguous storage and respect the extent. span<const T>
/// expresses read-only access through the view.
/// Outcome. data and size describe the elements. size_bytes gives the span's byte size. Index
/// only valid positions.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_14
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.14-std-span/Example.cpp
