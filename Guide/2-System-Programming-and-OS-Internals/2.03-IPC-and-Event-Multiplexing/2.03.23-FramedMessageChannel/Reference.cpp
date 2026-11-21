//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.23] FramedMessageChannel
//! ============================================================================
/// Index category: Portable Readiness
/// Header / Library: <sys/mman.h> and <fcntl.h> · POSIX libc

//! Signature / Prototype
/// struct FramedMessageChannel;

//! Definition and cost
/// Encodes a bounded big-endian length prefix followed by raw payload. It loops over partial
/// socket transfers.

//! Parameters, return value and failure states
/// Pass a connected stream and a payload within the declared size cap. Use one owner per message
/// direction or serialize writers.
/// Returns a complete payload or throws for truncated, oversized or failed frames.

//! Platform and build
/// Linux and macOS · short scratch path
/// From the repository root: cmake --build build --target guide_2_03_23
//# Complete program: Guide/2-System-Programming-and-OS-Internals/2.03-IPC-and-Event-Multiplexing/2.03.23-FramedMessageChannel/Example.cpp
