//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.19] std::memory_order
//! ============================================================================
/// Index category: Atomics and Memory Ordering
/// Header / Library: <atomic> · C++11 standard library. Scoped enumeration in C++20.

//! Signature / Prototype
/// // Scoped enum with an unspecified underlying type.
/// // Enumerators: relaxed, consume, acquire, release, acq_rel, seq_cst

//! Definition and cost
/// Selects ordering for atomic operations. A release store can synchronize with an acquire load
/// that reads the published value or a qualifying release sequence. Sequential consistency also
/// imposes a total order on sequentially consistent operations under the standard's rules.

//! Parameters, return value and failure states
/// Input. Use a supported order for the operation. A release store and an acquire load form a
/// publication protocol when the acquire observes the release.
/// Outcome. The selected order changes synchronization guarantees. Relaxed access provides
/// atomicity and per-object modification order without ordinary cross-object publication.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_19
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.19-std-memory-order/Example.cpp
