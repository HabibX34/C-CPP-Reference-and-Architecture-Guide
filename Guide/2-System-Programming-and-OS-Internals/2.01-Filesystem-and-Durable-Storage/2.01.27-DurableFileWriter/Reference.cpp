//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.27] DurableFileWriter
//! ============================================================================
/// Index category: Path and Crash-Durability Policy
/// Header / Library: <fcntl.h>, <unistd.h>, <sys/stat.h> · guide implementation

//! Signature / Prototype
/// struct DurableFileWriter;

//! Definition and cost
/// Stages data in a sibling file, checks writes and file sync, renames it and requests directory
/// sync.

//! Parameters, return value and failure states
/// Provide the trusted root and payload. A unique staging name or exclusive creation protects
/// concurrent attempts.
/// Distinguish failure before publication from a durability error after the rename. Clean up only
/// files the operation owns.

//! Platform and build
/// Linux and macOS · local filesystem
/// From the repository root: cmake --build build --target guide_2_01_27
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.01-Filesystem-and-Durable-Storage/2.01.27-DurableFileWriter/Example.cpp
