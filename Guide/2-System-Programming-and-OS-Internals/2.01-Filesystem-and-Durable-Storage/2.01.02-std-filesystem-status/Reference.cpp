//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.02] std::filesystem::status
//! ============================================================================
/// Index category: Path and Metadata
/// Header / Library: <filesystem> · C++20 standard library

//! Signature / Prototype
/// file_status status(const path& p);
/// file_status status(const path& p, error_code& ec) noexcept;

//! Definition and cost
/// Obtains file type and permission information after following symlinks.

//! Parameters, return value and failure states
/// Pass the pathname and optionally a writable status code. Use symlink_status when inspecting
/// the link itself.
/// Returns file_status. Check the status type and ec. Metadata is a snapshot and may change
/// before use.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_2_01_02
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.02-std-filesystem-status/Example.cpp
