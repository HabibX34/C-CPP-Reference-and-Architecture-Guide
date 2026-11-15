//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.01] std::filesystem::path
//! ============================================================================
/// Index category: Path and Metadata
/// Header / Library: <filesystem> · C++20 standard library

//! Signature / Prototype
/// class path;
/// template<class Source> path(const Source& source, format fmt = auto_format);

//! Definition and cost
/// Stores a pathname in the platform's native representation and provides lexical component
/// operations. Construction does not open the path.

//! Parameters, return value and failure states
/// Supply a supported source type and optional format. Use a wide native string or an explicitly
/// encoded boundary on Windows.
/// Path parsing and conversion can throw. Lexical normalization does not resolve symlinks or
/// establish containment.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_2_01_01
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.01-std-filesystem-path/Example.cpp
