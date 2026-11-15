//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.02] std::shared_ptr
//! ============================================================================
/// Index category: Smart Pointers
/// Header / Library: <memory> · C++ standard library

//! Signature / Prototype
/// template<class T> class shared_ptr;
/// shared_ptr(const shared_ptr& r) noexcept;
/// shared_ptr(shared_ptr&& r) noexcept;
/// element_type* get() const noexcept;
/// long use_count() const noexcept;

//! Definition and cost
/// Shares an ownership group through a control block. The last strong owner disposes of the
/// managed resource. Weak owners can keep the control block alive. An aliasing shared_ptr can
/// expose a pointer different from the managed pointer.

//! Parameters, return value and failure states
/// Input. Copy an existing shared_ptr to share its ownership group. Independently wrapping an
/// already-owned raw pointer can cause multiple deletions.
/// Outcome. Distinct shared_ptr instances sharing the same group can manage ownership
/// concurrently. The pointed-to data and concurrent mutation of one handle need separate
/// synchronization.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_02_02
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.02-Memory-Pointers/1.02.02-std-shared-ptr/Example.cpp
