//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.21] std::pmr::polymorphic_allocator
//! ============================================================================
/// Index category: Allocators and Memory Resources
/// Header / Library: <memory_resource> · C++17 standard library. Default template argument since
/// C++20.

//! Signature / Prototype
/// template<class Tp = byte> class polymorphic_allocator;
/// polymorphic_allocator() noexcept;
/// polymorphic_allocator(memory_resource* r);
/// [[nodiscard]] Tp* allocate(size_t n);
/// void deallocate(Tp* p, size_t n);

//! Definition and cost
/// An allocator with a borrowed memory_resource pointer. Allocator-aware containers use the same
/// static type even when their allocation policies differ at runtime. A container copy can select
/// the default resource through allocator selection rules.

//! Parameters, return value and failure states
/// Input. Supply a live non-null resource. For typed deallocation, pass the same element count
/// and a resource that compares equal.
/// Outcome. Allocation returns typed storage or throws. Explicitly supply the intended resource
/// when a copied container must use that resource.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_21
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.21-std-pmr-polymorphic-allocator/Example.cpp
