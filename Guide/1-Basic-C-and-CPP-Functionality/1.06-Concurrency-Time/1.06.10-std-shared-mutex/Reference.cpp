//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.10] std::shared_mutex
//! ============================================================================
/// Index category: Locks and Protected State
/// Header / Library: <shared_mutex> · C++17 standard library

//! Signature / Prototype
/// void lock();
/// void unlock();
/// void lock_shared();
/// bool try_lock_shared();
/// void unlock_shared();

//! Definition and cost
/// Allows multiple shared owners or one exclusive owner. It can support read-heavy workloads, but
/// scheduling and fairness are implementation-dependent. Reader-to-writer upgrades need an
/// explicit protocol and revalidation.

//! Parameters, return value and failure states
/// Input. Use shared mode for reads and exclusive mode for mutations. Use the same mutex for
/// every access to protected state.
/// Outcome. Shared acquisition can block or fail through the applicable lock error contract.
/// There is no portable upgrade operation.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_10
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.10-std-shared-mutex/Example.cpp
