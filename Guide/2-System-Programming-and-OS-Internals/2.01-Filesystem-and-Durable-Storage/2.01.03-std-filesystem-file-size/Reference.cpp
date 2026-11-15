//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.03] std::filesystem::file_size
//! ============================================================================
/// Index category: Path and Metadata
/// Header / Library: <filesystem> · C++20 standard library

//! Signature / Prototype
/// uintmax_t file_size(const path& p);
/// uintmax_t file_size(const path& p, error_code& ec) noexcept;

//! Definition and cost
/// Gets a regular file's logical size through filesystem metadata.

//! Parameters, return value and failure states
/// Pass a file pathname and optionally ec. Check size limits before allocating or casting.
/// Returns bytes on success. The ec overload returns uintmax_t(-1) on an error. Sparse storage
/// can consume fewer physical bytes.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_2_01_03
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.03-std-filesystem-file-size/Example.cpp
