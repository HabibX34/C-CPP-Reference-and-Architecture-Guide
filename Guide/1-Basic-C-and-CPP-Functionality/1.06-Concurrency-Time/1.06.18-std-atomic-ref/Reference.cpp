//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.18] std::atomic_ref
//! ============================================================================
/// Index category: Atomics and Memory Ordering
/// Header / Library: <atomic> · C++20 standard library

//! Signature / Prototype
/// template<class T> struct atomic_ref;
/// explicit atomic_ref(T&);
/// void store(T, memory_order = memory_order::seq_cst) const noexcept;
/// T load(memory_order = memory_order::seq_cst) const noexcept;

//! Definition and cost
/// Applies atomic operations to a separate object. That object must meet required_alignment and
/// outlive every referencing atomic_ref. While atomic_ref instances refer to it, access it
/// through atomic_ref instances.

//! Parameters, return value and failure states
/// Input. Bind to an appropriately aligned object of a supported trivially copyable type. Keep
/// the object in stable storage.
/// Outcome. Provides atomic operations without changing the object's declared type. Lock-free
/// status depends on the type and implementation.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_18
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.18-std-atomic-ref/Example.cpp
