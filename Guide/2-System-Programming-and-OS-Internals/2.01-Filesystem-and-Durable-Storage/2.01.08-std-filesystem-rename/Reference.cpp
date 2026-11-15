//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.08] std::filesystem::rename
//! ============================================================================
/// Index category: Atomic Replacement
/// Header / Library: <filesystem> · C++20 standard library

//! Signature / Prototype
/// void rename(const path& old_p, const path& new_p);
/// void rename(const path& old_p, const path& new_p, error_code& ec) noexcept;

//! Definition and cost
/// Changes a namespace entry with POSIX-like rename semantics. A single-filesystem rename can
/// provide atomic name visibility.

//! Parameters, return value and failure states
/// Pass source and destination paths. Keep staged replacements on the destination filesystem.
/// Returns void. Failure is reported through ec or filesystem_error. Crash durability needs
/// additional steps.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_2_01_08
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.08-std-filesystem-rename/Example.cpp
