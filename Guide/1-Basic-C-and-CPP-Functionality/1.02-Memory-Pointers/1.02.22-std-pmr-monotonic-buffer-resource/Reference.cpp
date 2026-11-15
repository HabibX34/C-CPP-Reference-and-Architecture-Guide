//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.22] std::pmr::monotonic_buffer_resource
//! ============================================================================
/// Index category: Allocators and Memory Resources
/// Header / Library: <memory_resource> · C++17 standard library

//! Signature / Prototype
/// // Selected public members of a memory_resource subclass
/// monotonic_buffer_resource(void* buffer, size_t buffer_size,
///                           memory_resource* upstream);
/// ~monotonic_buffer_resource() override;
/// void release();

//! Definition and cost
/// Serves allocations from an initial buffer and additional upstream blocks as needed. Individual
/// deallocation is a no-op. release returns upstream allocations and resets the resource state.
/// The arena is suited to a bounded phase such as one parse or frame.

//! Parameters, return value and failure states
/// Input. Keep the backing buffer and upstream resource alive. Supply null_memory_resource as
/// upstream when overflow must fail instead of allocating elsewhere.
/// Outcome. Allocation can throw when the configured capacity is exhausted. Destroy dependent
/// containers before releasing or destroying the arena.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_22
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.22-std-pmr-monotonic-buffer-resource/Example.cpp
