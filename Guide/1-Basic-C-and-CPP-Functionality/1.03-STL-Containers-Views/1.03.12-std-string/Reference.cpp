//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.12] std::string
//! ============================================================================
/// Index category: Text and Borrowed Ranges
/// Header / Library: <string> · C++ standard library

//! Signature / Prototype
/// using string = basic_string<char>;
/// constexpr const charT* c_str() const noexcept;
/// constexpr charT* data() noexcept;
/// constexpr size_type size() const noexcept;

//! Definition and cost
/// Owns a contiguous sequence of characters plus a trailing null. The sequence can contain
/// embedded nulls and can store arbitrary bytes. A small-string representation is an
/// implementation choice.

//! Parameters, return value and failure states
/// Input. Supply the explicit byte length when embedded nulls matter. Use data and size for a
/// bounded byte interface.
/// Outcome. c_str borrows a null-terminated representation. Modifying the owner can invalidate
/// addresses, and C-string consumers stop at the first null.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_12
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.12-std-string/Example.cpp
