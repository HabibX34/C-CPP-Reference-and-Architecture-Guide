//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.07] std::filesystem::remove
//! ============================================================================
/// Index category: Directory Changes
/// Header / Library: <filesystem> · C++20 standard library

//! Signature / Prototype
/// bool remove(const path& p);
/// bool remove(const path& p, error_code& ec) noexcept;

//! Definition and cost
/// Removes a file, link or empty directory entry. A symlink removal acts on the link.

//! Parameters, return value and failure states
/// Pass the entry path. Coordinate with other users when deletion races matter.
/// True means an entry was removed. Missing entries can return false without error. Inspect ec.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_2_01_07
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.07-std-filesystem-remove/Example.cpp
