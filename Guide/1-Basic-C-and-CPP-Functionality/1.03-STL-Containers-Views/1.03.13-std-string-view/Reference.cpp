//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.13] std::string_view
//! ============================================================================
/// Index category: Text and Borrowed Ranges
/// Header / Library: <string_view> · C++17 standard library

//! Signature / Prototype
/// using string_view = basic_string_view<char>;
/// constexpr basic_string_view(const charT* str, size_type len);
/// constexpr const_pointer data() const noexcept;
/// constexpr size_type size() const noexcept;

//! Definition and cost
/// Borrows a character range without owning or copying its storage. A substring view need not end
/// at a null terminator. Passing or returning a view does not extend its source's lifetime.

//! Parameters, return value and failure states
/// Input. Provide a valid character range that outlives every access. Use the length-taking
/// overload when the source is not a C string.
/// Outcome. data and size describe the range. The shown constructor borrows bytes and leaves
/// ownership with the caller.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_03_13
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.03-STL-Containers-Views/1.03.13-std-string-view/Example.cpp
