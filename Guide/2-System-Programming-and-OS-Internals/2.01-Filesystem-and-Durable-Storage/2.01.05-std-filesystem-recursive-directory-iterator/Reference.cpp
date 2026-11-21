//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.05] std::filesystem::recursive_directory_iterator
//! ============================================================================
/// Index category: Directory Walk
/// Header / Library: <filesystem> · C++20 standard library

//! Signature / Prototype
/// class recursive_directory_iterator;
/// explicit recursive_directory_iterator(const path& p);
/// recursive_directory_iterator(const path& p, error_code& ec);

//! Definition and cost
/// Walks nested directories. Default options avoid descending through directory symlinks.

//! Parameters, return value and failure states
/// Supply a root. Use explicit options and pruning when permissions, depth or symlinks matter.
/// Returns an iterator. Inspect iteration errors as well as construction errors. Following links
/// can introduce cycles.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_2_01_05
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.05-std-filesystem-recursive-directory-iterator/Example.cpp
