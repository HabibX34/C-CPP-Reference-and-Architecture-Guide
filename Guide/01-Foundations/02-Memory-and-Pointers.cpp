//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02] Memory & Pointers
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

/// Storage, object lifetime and ownership are separate properties. A pointer can identify storage
/// without referring to a live object of its type. An owning handle records who releases the
/// resource, while a borrowed pointer or view needs an external lifetime guarantee.
/// Automatic objects usually live until their enclosing scope exits. Static and thread storage have
/// different initialization and destruction rules. Dynamic storage lasts until it is released. An
/// array admits a one-past pointer for comparisons and iteration, but dereferencing it is undefined
/// behavior.

//! Smart Pointers

//! ================================================================
//! [1.02.01] std::unique_ptr
/// Header / Library  <memory> · C++ standard library
///
//! Signature / Prototype
/// template<class T, class D = default_delete<T>> class unique_ptr;
/// // Selected scalar observers and modifiers in C++20
/// pointer get() const noexcept;
/// pointer release() noexcept;
/// void reset(pointer p = pointer()) noexcept;
///
//! Core Definition
/// Owns one pointer with a deleter. Move transfers that ownership. The managed pointer and the
/// deleter determine representation. The array specialization uses array destruction and provides
/// indexing.
//! Parameters and Return Value
/// Input. Wrap a pointer only when this instance takes ownership and the deleter matches its
/// acquisition API. Deleters used during cleanup must avoid throwing.
/// Outcome. get borrows. release relinquishes ownership and returns the pointer without invoking
/// the deleter. reset replaces and disposes of the previous object.
//# Complete example  Guide/01-Foundations/Examples/1_02_01-std-unique-ptr.cpp

//! ================================================================
//! [1.02.02] std::shared_ptr
/// Header / Library  <memory> · C++ standard library
///
//! Signature / Prototype
/// template<class T> class shared_ptr;
/// shared_ptr(const shared_ptr& r) noexcept;
/// shared_ptr(shared_ptr&& r) noexcept;
/// element_type* get() const noexcept;
/// long use_count() const noexcept;
///
//! Core Definition
/// Shares an ownership group through a control block. The last strong owner disposes of the managed
/// resource. Weak owners can keep the control block alive. An aliasing shared_ptr can expose a
/// pointer different from the managed pointer.
//! Parameters and Return Value
/// Input. Copy an existing shared_ptr to share its ownership group. Independently wrapping an
/// already-owned raw pointer can cause multiple deletions.
/// Outcome. Distinct shared_ptr instances sharing the same group can manage ownership concurrently.
/// The pointed-to data and concurrent mutation of one handle need separate synchronization.
//# Complete example  Guide/01-Foundations/Examples/1_02_02-std-shared-ptr.cpp

//! ================================================================
//! [1.02.03] std::weak_ptr
/// Header / Library  <memory> · C++ standard library
///
//! Signature / Prototype
/// template<class T> class weak_ptr;
/// template<class Y> weak_ptr(const shared_ptr<Y>& r) noexcept;
/// bool expired() const noexcept;
/// shared_ptr<T> lock() const noexcept;
///
//! Core Definition
/// Observes a shared ownership group without extending the managed object's lifetime. It can break
/// a reference cycle or support an optional subscription. lock tests and acquires a strong owner as
/// one operation.
//! Parameters and Return Value
/// Input. Construct from a compatible shared_ptr or weak_ptr.
/// Outcome. lock returns an owning handle if the object is still alive, otherwise an empty handle.
/// An earlier expired check cannot reserve lifetime.
//# Complete example  Guide/01-Foundations/Examples/1_02_03-std-weak-ptr.cpp

//! ================================================================
//! [1.02.04] std::make_unique
/// Header / Library  <memory> · C++14 standard library. Selected C++20 declarations.
///
//! Signature / Prototype
/// template<class T, class... Args>
///   unique_ptr<T> make_unique(Args&&... args);
/// template<class T> unique_ptr<T> make_unique(size_t n);
///
//! Core Definition
/// Allocates and constructs an object under unique ownership. The first declaration applies to
/// non-arrays. The size-taking form is for arrays of unknown bound and value-initializes the
/// elements. Fixed-bound forms are deleted.
//! Parameters and Return Value
/// Input. Supply constructor arguments or the runtime element count for T[].
/// Outcome. Returns a unique_ptr with the default deleter. Allocation or construction failures
/// propagate as exceptions.
//# Complete example  Guide/01-Foundations/Examples/1_02_04-std-make-unique.cpp

//! ================================================================
//! [1.02.05] std::make_shared
/// Header / Library  <memory> · C++11 standard library. Array overloads were added in C++20.
///
//! Signature / Prototype
/// template<class T, class... Args>
///   shared_ptr<T> make_shared(Args&&... args);
/// template<class T> shared_ptr<T> make_shared(size_t N);
///
//! Core Definition
/// Constructs an object under shared ownership. Implementations can allocate the object and control
/// block together, and the standard recommends at most one allocation. If allocation is combined,
/// weak observers can retain the allocation after destruction of the object.
//! Parameters and Return Value
/// Input. Provide constructor arguments for a non-array or an element count for an array of unknown
/// bound.
/// Outcome. Returns an owning shared_ptr. Allocation and constructor failures propagate. Use the
/// shared_ptr constructor when a custom deleter is required.
//# Complete example  Guide/01-Foundations/Examples/1_02_05-std-make-shared.cpp

//! Raw Memory C-API

//! ================================================================
//! [1.02.06] std::malloc
/// Header / Library  <cstdlib> · C allocation API in the C++ standard library
///
//! Signature / Prototype
/// void* malloc(size_t size);
///
//! Core Definition
/// Acquires uninitialized storage. Its alignment covers objects with fundamental alignment
/// requirements. C++20 can implicitly create suitable implicit-lifetime objects in allocated
/// storage. A nontrivial constructor still needs explicit construction.
//! Parameters and Return Value
/// Input. Supply a byte count. Validate products before calling and use an explicit policy for zero
/// bytes.
/// Outcome. Returns a pointer or null on failure. Release with free or resize with realloc. For
/// zero bytes, behavior is implementation-defined within the C contract.
//# Complete example  Guide/01-Foundations/Examples/1_02_06-std-malloc.cpp

//! ================================================================
//! [1.02.07] std::calloc
/// Header / Library  <cstdlib> · C allocation API in the C++ standard library
///
//! Signature / Prototype
/// void* calloc(size_t nmemb, size_t size);
///
//! Core Definition
/// Allocates storage for a number of elements and initializes the storage to all-bits-zero.
/// All-bits-zero does not imply a null pointer or zero floating-point value on every
/// implementation.
//! Parameters and Return Value
/// Input. Provide the element count and byte size. Validate an external count against the
/// application's memory budget.
/// Outcome. Returns suitable storage or null on failure. Release it with free. Keep zero-size
/// requests outside code that expects usable storage.
//# Complete example  Guide/01-Foundations/Examples/1_02_07-std-calloc.cpp

//! ================================================================
//! [1.02.08] std::realloc
/// Header / Library  <cstdlib> · C allocation API in the C++ standard library
///
//! Signature / Prototype
/// void* realloc(void* ptr, size_t size);
///
//! Core Definition
/// Changes the size of a C allocation. The result preserves the original prefix up to the lesser
/// size. A successful resize invalidates the original pointer and its interior pointers, even if
/// the returned address has the same numerical value.
//! Parameters and Return Value
/// Input. Pass null or a still-owned pointer from the C allocator family and a strictly positive
/// new size. Use it for raw buffers or suitable implicit-lifetime data.
/// Outcome. Null on failure leaves the old allocation intact for a positive size. Capture the
/// result separately before replacing the owner.
//# Complete example  Guide/01-Foundations/Examples/1_02_08-std-realloc.cpp

//! ================================================================
//! [1.02.09] std::free
/// Header / Library  <cstdlib> · C allocation API in the C++ standard library
///
//! Signature / Prototype
/// void free(void* ptr);
///
//! Core Definition
/// Returns a C allocation to the allocator. It has no effect for a null pointer. The lifetime of
/// objects in the released storage ends and aliases become invalid.
//! Parameters and Return Value
/// Input. Pass the original allocation pointer or null. Interior pointers and pointers from new
/// violate the allocator contract.
/// Outcome. Returns void. Double-free, invalid deallocation and use after deallocation have
/// undefined behavior.
//# Complete example  Guide/01-Foundations/Examples/1_02_09-std-free.cpp

//! Object Construction and Alignment

//! ================================================================
//! [1.02.10] new
/// Header / Library  C++ core language. <new> declares allocation functions and tags.
///
//! Signature / Prototype
/// // Selected replaceable global allocation functions
/// void* operator new(std::size_t size);
/// void* operator new(std::size_t size, std::align_val_t alignment);
/// void* operator new(std::size_t size, const std::nothrow_t&) noexcept;
///
//! Core Definition
/// A new-expression acquires storage, then initializes an object. The selected allocation function
/// depends on the type, alignment and expression form. A matching deallocation function may be
/// called if initialization throws after allocation.
//! Parameters and Return Value
/// Input. Specify a complete object type and valid initializer. new T[n] pairs with delete[].
/// Outcome. A successful expression returns a typed pointer. Ordinary allocation failure throws
/// bad_alloc. The nothrow allocation form can return null and leaves constructor exceptions intact.
//# Complete example  Guide/01-Foundations/Examples/1_02_10-new.cpp

//! ================================================================
//! [1.02.11] delete
/// Header / Library  C++ core language. <new> declares global deallocation functions.
///
//! Signature / Prototype
/// void operator delete(void* ptr) noexcept;
/// void operator delete(void* ptr, std::size_t size) noexcept;
/// void operator delete(void* ptr, std::align_val_t alignment) noexcept;
///
//! Core Definition
/// A delete-expression ordinarily destroys the object and invokes a matching deallocation function.
/// delete[] is the separate array form. A virtual destructor allows ordinary deletion through an
/// appropriate polymorphic base pointer.
//! Parameters and Return Value
/// Input. Use the scalar or array form matching acquisition. Keep an owning RAII handle around
/// allocations that can be followed by exceptions.
/// Outcome. Returns void. Mismatched forms, double deletion and ordinary deletion through an
/// unsuitable base pointer cause undefined behavior.
//# Complete example  Guide/01-Foundations/Examples/1_02_11-delete.cpp

//! ================================================================
//! [1.02.12] std::construct_at
/// Header / Library  <memory> · C++20 standard library
///
//! Signature / Prototype
/// template<class T, class... Args>
///   constexpr T* construct_at(T* location, Args&&... args);
///
//! Core Definition
/// Performs placement construction at a caller-supplied location and returns the pointer to the
/// constructed object. Storage ownership and eventual destruction stay with the caller.
//! Parameters and Return Value
/// Input. Provide sufficient, correctly aligned storage and forwarded arguments. For the shown
/// non-array case, construction must be well-formed.
/// Outcome. Returns a pointer to the live object on success. A throwing constructor prevents
/// successful completion. Constant evaluation adds restrictions on the storage.
//# Complete example  Guide/01-Foundations/Examples/1_02_12-std-construct-at.cpp

//! ================================================================
//! [1.02.13] std::destroy_at
/// Header / Library  <memory> · C++17 standard library. constexpr and array support in C++20.
///
//! Signature / Prototype
/// template<class T> constexpr void destroy_at(T* location);
///
//! Core Definition
/// Destroys an object at the supplied address. C++20 recursively destroys array elements. It leaves
/// storage available for a later construction or for release by the storage owner.
//! Parameters and Return Value
/// Input. Pass a pointer to a live object of the appropriate type.
/// Outcome. Returns void. Use the pointer as a pointer to storage after lifetime ends, observing
/// lifetime and aliasing rules before access.
//# Complete example  Guide/01-Foundations/Examples/1_02_13-std-destroy-at.cpp

//! ================================================================
//! [1.02.14] std::align
/// Header / Library  <memory> · C++11 standard library
///
//! Signature / Prototype
/// void* align(size_t alignment, size_t size, void*& ptr, size_t& space);
///
//! Core Definition
/// Finds the first aligned address at which size bytes fit in the supplied range. On success, it
/// subtracts the leading padding from space. A caller implementing an arena separately consumes the
/// payload size.
//! Parameters and Return Value
/// Input. Use a power-of-two alignment, required size, starting pointer and available byte count.
/// Outcome. Returns the aligned pointer or null. On failure it leaves ptr and space unchanged.
//# Complete example  Guide/01-Foundations/Examples/1_02_14-std-align.cpp

//! Byte Operations and Representation

//! ================================================================
//! [1.02.15] std::memcpy
/// Header / Library  <cstring> · C byte-copy API in the C++ standard library
///
//! Signature / Prototype
/// void* memcpy(void* s1, const void* s2, size_t n);
///
//! Core Definition
/// Copies n bytes between nonoverlapping regions. It can copy the object representation of a
/// trivially copyable object. C++20 specifies implicit object creation at the destination in
/// appropriate cases. A byte representation can contain padding and is usually an unsuitable wire
/// format.
//! Parameters and Return Value
/// Input. Provide valid readable and writable regions for n bytes. Use memmove when overlap is
/// possible.
/// Outcome. Returns the destination pointer. Overlap or invalid regions violate the contract.
//# Complete example  Guide/01-Foundations/Examples/1_02_15-std-memcpy.cpp

//! ================================================================
//! [1.02.16] std::memmove
/// Header / Library  <cstring> · C byte-copy API in the C++ standard library
///
//! Signature / Prototype
/// void* memmove(void* s1, const void* s2, size_t n);
///
//! Core Definition
/// Copies bytes as if through a nonoverlapping temporary buffer. Implementations can choose a copy
/// direction or an optimized routine and need no temporary allocation.
//! Parameters and Return Value
/// Input. Provide valid regions of n bytes. The regions may overlap.
/// Outcome. Returns the destination. The operation moves byte representations and supplies no C++
/// move-constructor semantics.
//# Complete example  Guide/01-Foundations/Examples/1_02_16-std-memmove.cpp

//! ================================================================
//! [1.02.17] std::memset
/// Header / Library  <cstring> · C byte-fill API in the C++ standard library
///
//! Signature / Prototype
/// void* memset(void* s, int c, size_t n);
///
//! Core Definition
/// Fills a region with n copies of c converted to unsigned char. It operates on representations and
/// does not perform C++ assignment or arbitrary object initialization. Dead-store elimination can
/// remove an ordinary wipe.
//! Parameters and Return Value
/// Input. Supply a writable byte range and the intended byte value.
/// Outcome. Returns the destination. Filling a live nontrivial object or using this call for
/// guaranteed secret erasure requires a different contract.
//# Complete example  Guide/01-Foundations/Examples/1_02_17-std-memset.cpp

//! ================================================================
//! [1.02.18] std::bit_cast
/// Header / Library  <bit> · C++20 standard library
///
//! Signature / Prototype
/// template<class To, class From>
///   constexpr To bit_cast(const From& from) noexcept;
///
//! Core Definition
/// Produces a new value from the source object's representation. The two types must have equal size
/// and be trivially copyable. The source bits must satisfy the destination's representation and
/// lifetime rules. Byte order remains native.
//! Parameters and Return Value
/// Input. Supply the source and an explicit destination type. Check assumptions about padding,
/// endian order and representation validity at format boundaries.
/// Outcome. Returns by value with no reference alias. Constant evaluation is available when
/// additional type restrictions are met.
//# Complete example  Guide/01-Foundations/Examples/1_02_18-std-bit-cast.cpp

//! Allocators and Memory Resources

//! ================================================================
//! [1.02.19] std::allocator
/// Header / Library  <memory> · C++ standard library
///
//! Signature / Prototype
/// template<class T> class allocator;
/// [[nodiscard]] constexpr T* allocate(size_t n);
/// constexpr void deallocate(T* p, size_t n);
///
//! Core Definition
/// Provides typed storage to standard containers and lower-level callers. In C++20 allocate starts
/// the lifetime of an array object for storage bookkeeping without constructing its elements.
//! Parameters and Return Value
/// Input. Allocate n elements of capacity. Pass the corresponding pointer and original count when
/// deallocating.
/// Outcome. Allocation returns storage or throws bad_array_new_length or bad_alloc as specified.
/// Destroy constructed elements before returning storage.
//# Complete example  Guide/01-Foundations/Examples/1_02_19-std-allocator.cpp

//! ================================================================
//! [1.02.20] std::pmr::memory_resource
/// Header / Library  <memory_resource> · C++17 standard library
///
//! Signature / Prototype
/// // Public member excerpt. max_align is the synopsis default alignment.
/// virtual ~memory_resource();
/// [[nodiscard]] void* allocate(size_t bytes, size_t alignment = max_align);
/// void deallocate(void* p, size_t bytes, size_t alignment = max_align);
/// bool is_equal(const memory_resource& other) const noexcept;
///
//! Core Definition
/// A runtime-polymorphic allocator interface. Public byte-based operations delegate to
/// resource-specific virtual hooks. Two resources compare equal when each can release compatible
/// storage allocated by the other.
//! Parameters and Return Value
/// Input. Pass bytes and a power-of-two alignment. Deallocate with a compatible resource and the
/// allocation's original byte and alignment values.
/// Outcome. Allocation returns storage or throws. Clients that borrow the resource must release
/// their allocations before the resource dies.
//# Complete example  Guide/01-Foundations/Examples/1_02_20-std-pmr-memory-resource.cpp

//! ================================================================
//! [1.02.21] std::pmr::polymorphic_allocator
/// Header / Library  <memory_resource> · C++17 standard library. Default template argument since
/// C++20.
///
//! Signature / Prototype
/// template<class Tp = byte> class polymorphic_allocator;
/// polymorphic_allocator() noexcept;
/// polymorphic_allocator(memory_resource* r);
/// [[nodiscard]] Tp* allocate(size_t n);
/// void deallocate(Tp* p, size_t n);
///
//! Core Definition
/// An allocator with a borrowed memory_resource pointer. Allocator-aware containers use the same
/// static type even when their allocation policies differ at runtime. A container copy can select
/// the default resource through allocator selection rules.
//! Parameters and Return Value
/// Input. Supply a live non-null resource. For typed deallocation, pass the same element count and
/// a resource that compares equal.
/// Outcome. Allocation returns typed storage or throws. Explicitly supply the intended resource
/// when a copied container must use that resource.
//# Complete example  Guide/01-Foundations/Examples/1_02_21-std-pmr-polymorphic-allocator.cpp

//! ================================================================
//! [1.02.22] std::pmr::monotonic_buffer_resource
/// Header / Library  <memory_resource> · C++17 standard library
///
//! Signature / Prototype
/// // Selected public members of a memory_resource subclass
/// monotonic_buffer_resource(void* buffer, size_t buffer_size,
///                           memory_resource* upstream);
/// ~monotonic_buffer_resource() override;
/// void release();
///
//! Core Definition
/// Serves allocations from an initial buffer and additional upstream blocks as needed. Individual
/// deallocation is a no-op. release returns upstream allocations and resets the resource state. The
/// arena is suited to a bounded phase such as one parse or frame.
//! Parameters and Return Value
/// Input. Keep the backing buffer and upstream resource alive. Supply null_memory_resource as
/// upstream when overflow must fail instead of allocating elsewhere.
/// Outcome. Allocation can throw when the configured capacity is exhausted. Destroy dependent
/// containers before releasing or destroying the arena.
//# Complete example  Guide/01-Foundations/Examples/1_02_22-std-pmr-monotonic-buffer-resource.cpp
