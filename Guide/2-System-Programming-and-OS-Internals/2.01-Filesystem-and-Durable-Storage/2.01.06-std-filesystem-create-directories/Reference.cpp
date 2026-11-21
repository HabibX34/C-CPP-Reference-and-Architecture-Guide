//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.06] std::filesystem::create_directories
//! ============================================================================
/// Index category: Directory Changes
/// Header / Library: <filesystem> · C++20 standard library

//! Signature / Prototype
/// bool create_directories(const path& p);
/// bool create_directories(const path& p, error_code& ec);

//! Definition and cost
/// Creates missing path components, potentially through multiple filesystem calls.

//! Parameters, return value and failure states
/// Pass the directory path. Treat a preexisting non-directory component as an error.
/// True indicates a directory was created. False can mean it already existed. Check ec or catch
/// filesystem_error.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_2_01_06
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.06-std-filesystem-create-directories/Example.cpp
