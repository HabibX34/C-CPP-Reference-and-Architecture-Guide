//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.04] std::filesystem::directory_iterator
//! ============================================================================
/// Index category: Directory Walk
/// Header / Library: <filesystem> · C++20 standard library

//! Signature / Prototype
/// class directory_iterator;
/// explicit directory_iterator(const path& p);
/// directory_iterator(const path& p, error_code& ec);

//! Definition and cost
/// Traverses immediate directory entries using an input iterator. Enumeration order depends on
/// the filesystem.

//! Parameters, return value and failure states
/// Pass a directory path and optionally ec. Use increment(ec) for error-code iteration.
/// A default-constructed iterator is the end marker. Entry visibility under concurrent changes is
/// unspecified.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_2_01_04
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.04-std-filesystem-directory-iterator/Example.cpp
