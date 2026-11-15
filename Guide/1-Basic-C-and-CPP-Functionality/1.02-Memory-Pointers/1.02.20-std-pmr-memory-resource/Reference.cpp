//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.20] std::pmr::memory_resource
//! ============================================================================
/// Index category: Allocators and Memory Resources
/// Header / Library: <memory_resource> · C++17 standard library

//! Signature / Prototype
/// // Public member excerpt. max_align is the synopsis default alignment.
/// virtual ~memory_resource();
/// [[nodiscard]] void* allocate(size_t bytes, size_t alignment = max_align);
/// void deallocate(void* p, size_t bytes, size_t alignment = max_align);
/// bool is_equal(const memory_resource& other) const noexcept;

//! Definition and cost
/// A runtime-polymorphic allocator interface. Public byte-based operations delegate to
/// resource-specific virtual hooks. Two resources compare equal when each can release compatible
/// storage allocated by the other.

//! Parameters, return value and failure states
/// Input. Pass bytes and a power-of-two alignment. Deallocate with a compatible resource and the
/// allocation's original byte and alignment values.
/// Outcome. Allocation returns storage or throws. Clients that borrow the resource must release
/// their allocations before the resource dies.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_20
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.20-std-pmr-memory-resource/Example.cpp
