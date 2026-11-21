# Swift systems architecture complete reference

5 pillars · 22 sections · 95 category clusters · 469 expanded reference entries.

[Word manual](Swift_Reference_Complete.docx) · [Full tree](Architectural_Tree.txt) · [Examples](Examples/README.md) · [Validation](Validation_Report.json)

<a id="sw_01"></a>
# [Pillar 01 Core Swift Foundations Memory Runtime and Structured Concurrency](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/README.md)

<a id="sw_1_1"></a>
## [1.1 Memory Model and Core Language Contracts](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/README.md)

<a id="sw_1_1_1"></a>
### [1.1.1 Value semantics and type construction](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.1-Value-semantics-and-type-construction/README.md)

<a id="sw_1_1_1_01"></a>
#### [1.1.1.01 struct and memberwise initialization](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.1-Value-semantics-and-type-construction/1.1.1.01-struct-and-memberwise-initialization/README.md)

<a id="sw_1_1_1_02"></a>
#### [1.1.1.02 enum and associated values](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.1-Value-semantics-and-type-construction/1.1.1.02-enum-and-associated-values/README.md)

<a id="sw_1_1_1_03"></a>
#### [1.1.1.03 Optional and pattern matching](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.1-Value-semantics-and-type-construction/1.1.1.03-Optional-and-pattern-matching/README.md)

<a id="sw_1_1_1_04"></a>
#### [1.1.1.04 closures escaping captures and function values](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.1-Value-semantics-and-type-construction/1.1.1.04-closures-escaping-captures-and-function-va/README.md)

<a id="sw_1_1_2"></a>
### [1.1.2 Storage layout and ABI boundaries](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.2-Storage-layout-and-ABI-boundaries/README.md)

<a id="sw_1_1_2_01"></a>
#### [1.1.2.01 MemoryLayout<T>.size](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.2-Storage-layout-and-ABI-boundaries/1.1.2.01-MemoryLayout-T-size/README.md)

<a id="sw_1_1_2_02"></a>
#### [1.1.2.02 MemoryLayout<T>.stride and alignment](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.2-Storage-layout-and-ABI-boundaries/1.1.2.02-MemoryLayout-T-stride-and-alignment/README.md)

<a id="sw_1_1_2_03"></a>
#### [1.1.2.03 MemoryLayout<T>.offset(of:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.2-Storage-layout-and-ABI-boundaries/1.1.2.03-MemoryLayout-T-offset-of/README.md)

<a id="sw_1_1_2_04"></a>
#### [1.1.2.04 withExtendedLifetime(_:_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.2-Storage-layout-and-ABI-boundaries/1.1.2.04-withExtendedLifetime/README.md)

<a id="sw_1_1_2_05"></a>
#### [1.1.2.05 value semantics versus stack and heap placement](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.2-Storage-layout-and-ABI-boundaries/1.1.2.05-value-semantics-versus-stack-and-heap-plac/README.md)

<a id="sw_1_1_3"></a>
### [1.1.3 Copy on write and contiguous storage](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.3-Copy-on-write-and-contiguous-storage/README.md)

<a id="sw_1_1_3_01"></a>
#### [1.1.3.01 Array and ContiguousArray](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.3-Copy-on-write-and-contiguous-storage/1.1.3.01-Array-and-ContiguousArray/README.md)

<a id="sw_1_1_3_02"></a>
#### [1.1.3.02 Dictionary and Set storage behavior](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.3-Copy-on-write-and-contiguous-storage/1.1.3.02-Dictionary-and-Set-storage-behavior/README.md)

<a id="sw_1_1_3_03"></a>
#### [1.1.3.03 String UTF8View and Unicode boundaries](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.3-Copy-on-write-and-contiguous-storage/1.1.3.03-String-UTF8View-and-Unicode-boundaries/README.md)

<a id="sw_1_1_3_04"></a>
#### [1.1.3.04 isKnownUniquelyReferenced(_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.3-Copy-on-write-and-contiguous-storage/1.1.3.04-isKnownUniquelyReferenced/README.md)

<a id="sw_1_1_3_05"></a>
#### [1.1.3.05 ManagedBuffer and ManagedBufferPointer](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.3-Copy-on-write-and-contiguous-storage/1.1.3.05-ManagedBuffer-and-ManagedBufferPointer/README.md)

<a id="sw_1_1_3_06"></a>
#### [1.1.3.06 CopyOnWriteBuffer and uniqueness checks [design]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.3-Copy-on-write-and-contiguous-storage/1.1.3.06-CopyOnWriteBuffer-and-uniqueness-checks/README.md)

<a id="sw_1_1_4"></a>
### [1.1.4 Generics existentials and resilience](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.4-Generics-existentials-and-resilience/README.md)

<a id="sw_1_1_4_01"></a>
#### [1.1.4.01 protocol associatedtype and generic constraints](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.4-Generics-existentials-and-resilience/1.1.4.01-protocol-associatedtype-and-generic-constr/README.md)

<a id="sw_1_1_4_02"></a>
#### [1.1.4.02 some and any with witness dispatch](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.4-Generics-existentials-and-resilience/1.1.4.02-some-and-any-with-witness-dispatch/README.md)

<a id="sw_1_1_4_03"></a>
#### [1.1.4.03 @frozen and library evolution](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.4-Generics-existentials-and-resilience/1.1.4.03-frozen-and-library-evolution/README.md)

<a id="sw_1_1_4_04"></a>
#### [1.1.4.04 @inlinable and @usableFromInline](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.4-Generics-existentials-and-resilience/1.1.4.04-inlinable-and-usableFromInline/README.md)

<a id="sw_1_1_5"></a>
### [1.1.5 Ownership exclusivity and errors](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.5-Ownership-exclusivity-and-errors/README.md)

<a id="sw_1_1_5_01"></a>
#### [1.1.5.01 inout and exclusive access enforcement](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.5-Ownership-exclusivity-and-errors/1.1.5.01-inout-and-exclusive-access-enforcement/README.md)

<a id="sw_1_1_5_02"></a>
#### [1.1.5.02 borrowing consuming and consume](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.5-Ownership-exclusivity-and-errors/1.1.5.02-borrowing-consuming-and-consume/README.md)

<a id="sw_1_1_5_03"></a>
#### [1.1.5.03 Copyable and noncopyable types](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.5-Ownership-exclusivity-and-errors/1.1.5.03-Copyable-and-noncopyable-types/README.md)

<a id="sw_1_1_5_04"></a>
#### [1.1.5.04 throws typed throws and Result](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.5-Ownership-exclusivity-and-errors/1.1.5.04-throws-typed-throws-and-Result/README.md)

<a id="sw_1_1_5_05"></a>
#### [1.1.5.05 defer and deterministic cleanup](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.5-Ownership-exclusivity-and-errors/1.1.5.05-defer-and-deterministic-cleanup/README.md)

<a id="sw_1_1_6"></a>
### [1.1.6 Numeric and byte order contracts](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.6-Numeric-and-byte-order-contracts/README.md)

<a id="sw_1_1_6_01"></a>
#### [1.1.6.01 FixedWidthInteger and overflow reporting](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.6-Numeric-and-byte-order-contracts/1.1.6.01-FixedWidthInteger-and-overflow-reporting/README.md)

<a id="sw_1_1_6_02"></a>
#### [1.1.6.02 bigEndian littleEndian and byteSwapped](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.6-Numeric-and-byte-order-contracts/1.1.6.02-bigEndian-littleEndian-and-byteSwapped/README.md)

<a id="sw_1_1_6_03"></a>
#### [1.1.6.03 Float Double and finite value validation](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.6-Numeric-and-byte-order-contracts/1.1.6.03-Float-Double-and-finite-value-validation/README.md)

<a id="sw_1_1_6_04"></a>
#### [1.1.6.04 checked sizes offsets and integer conversions](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.1-Memory-Model-and-Core-Language-Contracts/1.1.6-Numeric-and-byte-order-contracts/1.1.6.04-checked-sizes-offsets-and-integer-conversi/README.md)

<a id="sw_1_2"></a>
## [1.2 ARC Internals and Object Lifetimes](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/README.md)

<a id="sw_1_2_1"></a>
### [1.2.1 Strong ownership and destruction](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.1-Strong-ownership-and-destruction/README.md)

<a id="sw_1_2_1_01"></a>
#### [1.2.1.01 class initialization and strong references](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.1-Strong-ownership-and-destruction/1.2.1.01-class-initialization-and-strong-references/README.md)

<a id="sw_1_2_1_02"></a>
#### [1.2.1.02 deinit and the final release](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.1-Strong-ownership-and-destruction/1.2.1.02-deinit-and-the-final-release/README.md)

<a id="sw_1_2_1_03"></a>
#### [1.2.1.03 retain cycles across object graphs](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.1-Strong-ownership-and-destruction/1.2.1.03-retain-cycles-across-object-graphs/README.md)

<a id="sw_1_2_1_04"></a>
#### [1.2.1.04 autoreleasepool(invoking:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.1-Strong-ownership-and-destruction/1.2.1.04-autoreleasepool-invoking/README.md)

<a id="sw_1_2_2"></a>
### [1.2.2 Weak and unowned references](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.2-Weak-and-unowned-references/README.md)

<a id="sw_1_2_2_01"></a>
#### [1.2.2.01 weak references and zeroing behavior](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.2-Weak-and-unowned-references/1.2.2.01-weak-references-and-zeroing-behavior/README.md)

<a id="sw_1_2_2_02"></a>
#### [1.2.2.02 unowned references and lifetime preconditions](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.2-Weak-and-unowned-references/1.2.2.02-unowned-references-and-lifetime-preconditi/README.md)

<a id="sw_1_2_2_03"></a>
#### [1.2.2.03 unowned unsafe and explicit risk boundaries](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.2-Weak-and-unowned-references/1.2.2.03-unowned-unsafe-and-explicit-risk-boundarie/README.md)

<a id="sw_1_2_2_04"></a>
#### [1.2.2.04 closure capture lists and nested task captures](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.2-Weak-and-unowned-references/1.2.2.04-closure-capture-lists-and-nested-task-capt/README.md)

<a id="sw_1_2_3"></a>
### [1.2.3 Runtime representation and diagnostics](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.3-Runtime-representation-and-diagnostics/README.md)

<a id="sw_1_2_3_01"></a>
#### [1.2.3.01 heap object headers and metadata pointers](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.3-Runtime-representation-and-diagnostics/1.2.3.01-heap-object-headers-and-metadata-pointers/README.md)

<a id="sw_1_2_3_02"></a>
#### [1.2.3.02 inline reference counts and side tables](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.3-Runtime-representation-and-diagnostics/1.2.3.02-inline-reference-counts-and-side-tables/README.md)

<a id="sw_1_2_3_03"></a>
#### [1.2.3.03 swift_retain and swift_release implementation study](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.3-Runtime-representation-and-diagnostics/1.2.3.03-swift-retain-and-swift-release-implementat/README.md)

<a id="sw_1_2_3_04"></a>
#### [1.2.3.04 weak runtime operations implementation study](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.3-Runtime-representation-and-diagnostics/1.2.3.04-weak-runtime-operations-implementation-stu/README.md)

<a id="sw_1_2_3_05"></a>
#### [1.2.3.05 Allocations Leaks and Memory Graph diagnostics](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.3-Runtime-representation-and-diagnostics/1.2.3.05-Allocations-Leaks-and-Memory-Graph-diagnos/README.md)

<a id="sw_1_2_4"></a>
### [1.2.4 Unmanaged and Core Foundation ownership](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.4-Unmanaged-and-Core-Foundation-ownership/README.md)

<a id="sw_1_2_4_01"></a>
#### [1.2.4.01 Unmanaged.passRetained(_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.4-Unmanaged-and-Core-Foundation-ownership/1.2.4.01-Unmanaged-passRetained/README.md)

<a id="sw_1_2_4_02"></a>
#### [1.2.4.02 Unmanaged.passUnretained(_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.4-Unmanaged-and-Core-Foundation-ownership/1.2.4.02-Unmanaged-passUnretained/README.md)

<a id="sw_1_2_4_03"></a>
#### [1.2.4.03 takeRetainedValue() and takeUnretainedValue()](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.4-Unmanaged-and-Core-Foundation-ownership/1.2.4.03-takeRetainedValue-and-takeUnretainedValue/README.md)

<a id="sw_1_2_4_04"></a>
#### [1.2.4.04 toOpaque() and fromOpaque(_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.4-Unmanaged-and-Core-Foundation-ownership/1.2.4.04-toOpaque-and-fromOpaque/README.md)

<a id="sw_1_2_4_05"></a>
#### [1.2.4.05 CF ownership annotations and allocator pairing](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.2-ARC-Internals-and-Object-Lifetimes/1.2.4-Unmanaged-and-Core-Foundation-ownership/1.2.4.05-CF-ownership-annotations-and-allocator-pai/README.md)

<a id="sw_1_3"></a>
## [1.3 Unsafe Memory Raw Buffers and Lifetime Checked Views](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/README.md)

<a id="sw_1_3_1"></a>
### [1.3.1 Typed allocation and initialization state](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.1-Typed-allocation-and-initialization-state/README.md)

<a id="sw_1_3_1_01"></a>
#### [1.3.1.01 UnsafePointer<Pointee>](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.1-Typed-allocation-and-initialization-state/1.3.1.01-UnsafePointer-Pointee/README.md)

<a id="sw_1_3_1_02"></a>
#### [1.3.1.02 UnsafeMutablePointer.allocate(capacity:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.1-Typed-allocation-and-initialization-state/1.3.1.02-UnsafeMutablePointer-allocate-capacity/README.md)

<a id="sw_1_3_1_03"></a>
#### [1.3.1.03 initialize(to:) and initialize(repeating:count:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.1-Typed-allocation-and-initialization-state/1.3.1.03-initialize-to-and-initialize-repeating-cou/README.md)

<a id="sw_1_3_1_04"></a>
#### [1.3.1.04 move() deinitialize(count:) and deallocate()](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.1-Typed-allocation-and-initialization-state/1.3.1.04-move-deinitialize-count-and-deallocate/README.md)

<a id="sw_1_3_2"></a>
### [1.3.2 Raw memory and binding](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.2-Raw-memory-and-binding/README.md)

<a id="sw_1_3_2_01"></a>
#### [1.3.2.01 UnsafeRawPointer and UnsafeMutableRawPointer](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.2-Raw-memory-and-binding/1.3.2.01-UnsafeRawPointer-and-UnsafeMutableRawPoint/README.md)

<a id="sw_1_3_2_02"></a>
#### [1.3.2.02 load(as:) and loadUnaligned(as:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.2-Raw-memory-and-binding/1.3.2.02-load-as-and-loadUnaligned-as/README.md)

<a id="sw_1_3_2_03"></a>
#### [1.3.2.03 storeBytes(of:as:) and copyMemory(from:byteCount:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.2-Raw-memory-and-binding/1.3.2.03-storeBytes-of-as-and-copyMemory-from-byteC/README.md)

<a id="sw_1_3_2_04"></a>
#### [1.3.2.04 bindMemory(to:capacity:) and assumingMemoryBound(to:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.2-Raw-memory-and-binding/1.3.2.04-bindMemory-to-capacity-and-assumingMemoryB/README.md)

<a id="sw_1_3_2_05"></a>
#### [1.3.2.05 alignment provenance and initialized memory rules](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.2-Raw-memory-and-binding/1.3.2.05-alignment-provenance-and-initialized-memor/README.md)

<a id="sw_1_3_3"></a>
### [1.3.3 Buffer views and temporary borrows](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.3-Buffer-views-and-temporary-borrows/README.md)

<a id="sw_1_3_3_01"></a>
#### [1.3.3.01 UnsafeBufferPointer and UnsafeMutableBufferPointer](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.3-Buffer-views-and-temporary-borrows/1.3.3.01-UnsafeBufferPointer-and-UnsafeMutableBuffe/README.md)

<a id="sw_1_3_3_02"></a>
#### [1.3.3.02 UnsafeRawBufferPointer and UnsafeMutableRawBufferPointer](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.3-Buffer-views-and-temporary-borrows/1.3.3.02-UnsafeRawBufferPointer-and-UnsafeMutableRa/README.md)

<a id="sw_1_3_3_03"></a>
#### [1.3.3.03 withUnsafePointer(to:_:) and withUnsafeMutablePointer(to:_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.3-Buffer-views-and-temporary-borrows/1.3.3.03-withUnsafePointer-to-and-withUnsafeMutable/README.md)

<a id="sw_1_3_3_04"></a>
#### [1.3.3.04 withUnsafeBytes(of:_:) and withUnsafeMutableBytes(of:_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.3-Buffer-views-and-temporary-borrows/1.3.3.04-withUnsafeBytes-of-and-withUnsafeMutableBy/README.md)

<a id="sw_1_3_3_05"></a>
#### [1.3.3.05 withUnsafeTemporaryAllocation(of:capacity:_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.3-Buffer-views-and-temporary-borrows/1.3.3.05-withUnsafeTemporaryAllocation-of-capacity/README.md)

<a id="sw_1_3_4"></a>
### [1.3.4 Foundation bytes and C strings](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.4-Foundation-bytes-and-C-strings/README.md)

<a id="sw_1_3_4_01"></a>
#### [1.3.4.01 Data.withUnsafeBytes(_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.4-Foundation-bytes-and-C-strings/1.3.4.01-Data-withUnsafeBytes/README.md)

<a id="sw_1_3_4_02"></a>
#### [1.3.4.02 Data.withUnsafeMutableBytes(_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.4-Foundation-bytes-and-C-strings/1.3.4.02-Data-withUnsafeMutableBytes/README.md)

<a id="sw_1_3_4_03"></a>
#### [1.3.4.03 String.withCString(_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.4-Foundation-bytes-and-C-strings/1.3.4.03-String-withCString/README.md)

<a id="sw_1_3_4_04"></a>
#### [1.3.4.04 String(decoding:as:) and validated UTF8 decoding](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.4-Foundation-bytes-and-C-strings/1.3.4.04-String-decoding-as-and-validated-UTF8-deco/README.md)

<a id="sw_1_3_4_05"></a>
#### [1.3.4.05 pointer escape across await and callback boundaries](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.4-Foundation-bytes-and-C-strings/1.3.4.05-pointer-escape-across-await-and-callback-b/README.md)

<a id="sw_1_3_5"></a>
### [1.3.5 Version gated safe memory facilities](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.5-Version-gated-safe-memory-facilities/README.md)

<a id="sw_1_3_5_01"></a>
#### [1.3.5.01 Span and MutableSpan [Swift 6.2+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.5-Version-gated-safe-memory-facilities/1.3.5.01-Span-and-MutableSpan/README.md)

<a id="sw_1_3_5_02"></a>
#### [1.3.5.02 RawSpan and MutableRawSpan [Swift 6.2+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.5-Version-gated-safe-memory-facilities/1.3.5.02-RawSpan-and-MutableRawSpan/README.md)

<a id="sw_1_3_5_03"></a>
#### [1.3.5.03 InlineArray [Swift 6.2+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.5-Version-gated-safe-memory-facilities/1.3.5.03-InlineArray/README.md)

<a id="sw_1_3_5_04"></a>
#### [1.3.5.04 nonescapable types and lifetime dependencies [Swift 6.2+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.5-Version-gated-safe-memory-facilities/1.3.5.04-nonescapable-types-and-lifetime-dependenci/README.md)

<a id="sw_1_3_5_05"></a>
#### [1.3.5.05 withTemporaryAllocation [Swift 6.4+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.5-Version-gated-safe-memory-facilities/1.3.5.05-withTemporaryAllocation/README.md)

<a id="sw_1_3_5_06"></a>
#### [1.3.5.06 Ref and MutableRef borrowed values [Swift 6.4+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.5-Version-gated-safe-memory-facilities/1.3.5.06-Ref-and-MutableRef-borrowed-values/README.md)

<a id="sw_1_3_5_07"></a>
#### [1.3.5.07 UniqueBox and UniqueArray ownership [Swift 6.4+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.5-Version-gated-safe-memory-facilities/1.3.5.07-UniqueBox-and-UniqueArray-ownership/README.md)

<a id="sw_1_3_5_08"></a>
#### [1.3.5.08 Iterable and borrowing iteration [Swift 6.4+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.3-Unsafe-Memory-Raw-Buffers-and-Lifetime-Che/1.3.5-Version-gated-safe-memory-facilities/1.3.5.08-Iterable-and-borrowing-iteration/README.md)

<a id="sw_1_4"></a>
## [1.4 Swift 6 Structured Concurrency and Actor Runtime](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/README.md)

<a id="sw_1_4_1"></a>
### [1.4.1 Tasks suspension and cancellation](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.1-Tasks-suspension-and-cancellation/README.md)

<a id="sw_1_4_1_01"></a>
#### [1.4.1.01 async await and suspension records](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.1-Tasks-suspension-and-cancellation/1.4.1.01-async-await-and-suspension-records/README.md)

<a id="sw_1_4_1_02"></a>
#### [1.4.1.02 Task.init and Task.detached](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.1-Tasks-suspension-and-cancellation/1.4.1.02-Task-init-and-Task-detached/README.md)

<a id="sw_1_4_1_03"></a>
#### [1.4.1.03 Task.cancel() isCancelled and checkCancellation()](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.1-Tasks-suspension-and-cancellation/1.4.1.03-Task-cancel-isCancelled-and-checkCancellat/README.md)

<a id="sw_1_4_1_04"></a>
#### [1.4.1.04 withTaskCancellationHandler(operation:onCancel:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.1-Tasks-suspension-and-cancellation/1.4.1.04-withTaskCancellationHandler-operation-onCa/README.md)

<a id="sw_1_4_1_05"></a>
#### [1.4.1.05 Clock ContinuousClock and Task.sleep(for:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.1-Tasks-suspension-and-cancellation/1.4.1.05-Clock-ContinuousClock-and-Task-sleep-for/README.md)

<a id="sw_1_4_1_06"></a>
#### [1.4.1.06 TaskPriority TaskLocal and task inheritance](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.1-Tasks-suspension-and-cancellation/1.4.1.06-TaskPriority-TaskLocal-and-task-inheritanc/README.md)

<a id="sw_1_4_2"></a>
### [1.4.2 Structured child task lifetimes](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.2-Structured-child-task-lifetimes/README.md)

<a id="sw_1_4_2_01"></a>
#### [1.4.2.01 async let and scope exit](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.2-Structured-child-task-lifetimes/1.4.2.01-async-let-and-scope-exit/README.md)

<a id="sw_1_4_2_02"></a>
#### [1.4.2.02 withTaskGroup(of:returning:body:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.2-Structured-child-task-lifetimes/1.4.2.02-withTaskGroup-of-returning-body/README.md)

<a id="sw_1_4_2_03"></a>
#### [1.4.2.03 withThrowingTaskGroup(of:returning:body:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.2-Structured-child-task-lifetimes/1.4.2.03-withThrowingTaskGroup-of-returning-body/README.md)

<a id="sw_1_4_2_04"></a>
#### [1.4.2.04 TaskGroup.addTask next and cancelAll](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.2-Structured-child-task-lifetimes/1.4.2.04-TaskGroup-addTask-next-and-cancelAll/README.md)

<a id="sw_1_4_2_05"></a>
#### [1.4.2.05 BoundedTaskMap and cooperative work admission [design]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.2-Structured-child-task-lifetimes/1.4.2.05-BoundedTaskMap-and-cooperative-work-admiss/README.md)

<a id="sw_1_4_3"></a>
### [1.4.3 Actors executors and reentrancy](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.3-Actors-executors-and-reentrancy/README.md)

<a id="sw_1_4_3_01"></a>
#### [1.4.3.01 actor isolation and executor jobs](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.3-Actors-executors-and-reentrancy/1.4.3.01-actor-isolation-and-executor-jobs/README.md)

<a id="sw_1_4_3_02"></a>
#### [1.4.3.02 actor reentrancy across await](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.3-Actors-executors-and-reentrancy/1.4.3.02-actor-reentrancy-across-await/README.md)

<a id="sw_1_4_3_03"></a>
#### [1.4.3.03 @MainActor and MainActor.run](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.3-Actors-executors-and-reentrancy/1.4.3.03-MainActor-and-MainActor-run/README.md)

<a id="sw_1_4_3_04"></a>
#### [1.4.3.04 nonisolated isolated and isolated parameters](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.3-Actors-executors-and-reentrancy/1.4.3.04-nonisolated-isolated-and-isolated-paramete/README.md)

<a id="sw_1_4_3_05"></a>
#### [1.4.3.05 SerialExecutor and custom executor requirements](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.3-Actors-executors-and-reentrancy/1.4.3.05-SerialExecutor-and-custom-executor-require/README.md)

<a id="sw_1_4_3_06"></a>
#### [1.4.3.06 ActorTransaction with generation validation [design]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.3-Actors-executors-and-reentrancy/1.4.3.06-ActorTransaction-with-generation-validatio/README.md)

<a id="sw_1_4_4"></a>
### [1.4.4 Sendability and compiler configuration](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.4-Sendability-and-compiler-configuration/README.md)

<a id="sw_1_4_4_01"></a>
#### [1.4.4.01 Sendable and @Sendable closures](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.4-Sendability-and-compiler-configuration/1.4.4.01-Sendable-and-Sendable-closures/README.md)

<a id="sw_1_4_4_02"></a>
#### [1.4.4.02 sending and region based isolation](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.4-Sendability-and-compiler-configuration/1.4.4.02-sending-and-region-based-isolation/README.md)

<a id="sw_1_4_4_03"></a>
#### [1.4.4.03 @unchecked Sendable audit boundaries](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.4-Sendability-and-compiler-configuration/1.4.4.03-unchecked-Sendable-audit-boundaries/README.md)

<a id="sw_1_4_4_04"></a>
#### [1.4.4.04 @preconcurrency imports and migration diagnostics](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.4-Sendability-and-compiler-configuration/1.4.4.04-preconcurrency-imports-and-migration-diagn/README.md)

<a id="sw_1_4_4_05"></a>
#### [1.4.4.05 Swift 6 language mode and complete checking](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.4-Sendability-and-compiler-configuration/1.4.4.05-Swift-6-language-mode-and-complete-checkin/README.md)

<a id="sw_1_4_4_06"></a>
#### [1.4.4.06 default isolation and @concurrent [Swift 6.2+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.4-Sendability-and-compiler-configuration/1.4.4.06-default-isolation-and-concurrent/README.md)

<a id="sw_1_4_5"></a>
### [1.4.5 Continuations and asynchronous sequences](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.5-Continuations-and-asynchronous-sequences/README.md)

<a id="sw_1_4_5_01"></a>
#### [1.4.5.01 withCheckedContinuation(isolation:function:_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.5-Continuations-and-asynchronous-sequences/1.4.5.01-withCheckedContinuation-isolation-function/README.md)

<a id="sw_1_4_5_02"></a>
#### [1.4.5.02 withCheckedThrowingContinuation(isolation:function:_:)](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.5-Continuations-and-asynchronous-sequences/1.4.5.02-withCheckedThrowingContinuation-isolation/README.md)

<a id="sw_1_4_5_03"></a>
#### [1.4.5.03 AsyncStream and AsyncThrowingStream](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.5-Continuations-and-asynchronous-sequences/1.4.5.03-AsyncStream-and-AsyncThrowingStream/README.md)

<a id="sw_1_4_5_04"></a>
#### [1.4.5.04 Continuation.yield finish and onTermination](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.5-Continuations-and-asynchronous-sequences/1.4.5.04-Continuation-yield-finish-and-onTerminatio/README.md)

<a id="sw_1_4_5_05"></a>
#### [1.4.5.05 OneShotCompletionGate and cancellation races [design]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.5-Continuations-and-asynchronous-sequences/1.4.5.05-OneShotCompletionGate-and-cancellation-rac/README.md)

<a id="sw_1_4_5_06"></a>
#### [1.4.5.06 BoundedEventChannel and overflow policy [design]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.5-Continuations-and-asynchronous-sequences/1.4.5.06-BoundedEventChannel-and-overflow-policy/README.md)

<a id="sw_1_4_6"></a>
### [1.4.6 Runtime limits and verification](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.6-Runtime-limits-and-verification/README.md)

<a id="sw_1_4_6_01"></a>
#### [1.4.6.01 cooperative thread pool and blocking hazards](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.6-Runtime-limits-and-verification/1.4.6.01-cooperative-thread-pool-and-blocking-hazar/README.md)

<a id="sw_1_4_6_02"></a>
#### [1.4.6.02 Task.yield() and priority inversion diagnostics](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.6-Runtime-limits-and-verification/1.4.6.02-Task-yield-and-priority-inversion-diagnost/README.md)

<a id="sw_1_4_6_03"></a>
#### [1.4.6.03 withTaskCancellationShield [Swift 6.4+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.6-Runtime-limits-and-verification/1.4.6.03-withTaskCancellationShield/README.md)

<a id="sw_1_4_6_04"></a>
#### [1.4.6.04 asynchronous defer cleanup [Swift 6.4+]](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.6-Runtime-limits-and-verification/1.4.6.04-asynchronous-defer-cleanup/README.md)

<a id="sw_1_4_6_05"></a>
#### [1.4.6.05 Swift Testing XCTest and deterministic clocks](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.6-Runtime-limits-and-verification/1.4.6.05-Swift-Testing-XCTest-and-deterministic-clo/README.md)

<a id="sw_1_4_6_06"></a>
#### [1.4.6.06 Thread Sanitizer and actor race diagnostics](Reference/01-Core-Swift-Foundations-Memory-Runtime-and/1.4-Swift-6-Structured-Concurrency-and-Actor-R/1.4.6-Runtime-limits-and-verification/1.4.6.06-Thread-Sanitizer-and-actor-race-diagnostic/README.md)

<a id="sw_02"></a>
# [Pillar 02 Native App Architecture and UI Engineering](Reference/02-Native-App-Architecture-and-UI-Engineering/README.md)

<a id="sw_2_1"></a>
## [2.1 App Scene and Background Lifecycle](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/README.md)

<a id="sw_2_1_1"></a>
### [2.1.1 Launch construction and dependency ownership](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.1-Launch-construction-and-dependency-ownersh/README.md)

<a id="sw_2_1_1_01"></a>
#### [2.1.1.01 @main App and Scene](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.1-Launch-construction-and-dependency-ownersh/2.1.1.01-main-App-and-Scene/README.md)

<a id="sw_2_1_1_02"></a>
#### [2.1.1.02 WindowGroup and scene identity](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.1-Launch-construction-and-dependency-ownersh/2.1.1.02-WindowGroup-and-scene-identity/README.md)

<a id="sw_2_1_1_03"></a>
#### [2.1.1.03 UIApplicationDelegateAdaptor [iOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.1-Launch-construction-and-dependency-ownersh/2.1.1.03-UIApplicationDelegateAdaptor/README.md)

<a id="sw_2_1_1_04"></a>
#### [2.1.1.04 NSApplicationDelegateAdaptor [macOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.1-Launch-construction-and-dependency-ownersh/2.1.1.04-NSApplicationDelegateAdaptor/README.md)

<a id="sw_2_1_1_05"></a>
#### [2.1.1.05 AppCompositionRoot and launch dependency graph [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.1-Launch-construction-and-dependency-ownersh/2.1.1.05-AppCompositionRoot-and-launch-dependency-g/README.md)

<a id="sw_2_1_2"></a>
### [2.1.2 Scene transitions and restoration](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.2-Scene-transitions-and-restoration/README.md)

<a id="sw_2_1_2_01"></a>
#### [2.1.2.01 ScenePhase and scenePhase environment](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.2-Scene-transitions-and-restoration/2.1.2.01-ScenePhase-and-scenePhase-environment/README.md)

<a id="sw_2_1_2_02"></a>
#### [2.1.2.02 task(id:priority:_:) and view cancellation](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.2-Scene-transitions-and-restoration/2.1.2.02-task-id-priority-and-view-cancellation/README.md)

<a id="sw_2_1_2_03"></a>
#### [2.1.2.03 onChange(of:initial:_:) and lifecycle ordering](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.2-Scene-transitions-and-restoration/2.1.2.03-onChange-of-initial-and-lifecycle-ordering/README.md)

<a id="sw_2_1_2_04"></a>
#### [2.1.2.04 SceneStorage and per window restoration](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.2-Scene-transitions-and-restoration/2.1.2.04-SceneStorage-and-per-window-restoration/README.md)

<a id="sw_2_1_2_05"></a>
#### [2.1.2.05 SceneSessionCoordinator and reconnect policy [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.2-Scene-transitions-and-restoration/2.1.2.05-SceneSessionCoordinator-and-reconnect-poli/README.md)

<a id="sw_2_1_3"></a>
### [2.1.3 Background work and suspension](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.3-Background-work-and-suspension/README.md)

<a id="sw_2_1_3_01"></a>
#### [2.1.3.01 BGTaskScheduler.register and submit [iOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.3-Background-work-and-suspension/2.1.3.01-BGTaskScheduler-register-and-submit/README.md)

<a id="sw_2_1_3_02"></a>
#### [2.1.3.02 BGAppRefreshTask and BGProcessingTask [iOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.3-Background-work-and-suspension/2.1.3.02-BGAppRefreshTask-and-BGProcessingTask/README.md)

<a id="sw_2_1_3_03"></a>
#### [2.1.3.03 BGTask.expirationHandler and setTaskCompleted [iOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.3-Background-work-and-suspension/2.1.3.03-BGTask-expirationHandler-and-setTaskComple/README.md)

<a id="sw_2_1_3_04"></a>
#### [2.1.3.04 UIApplication.beginBackgroundTask and endBackgroundTask [iOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.3-Background-work-and-suspension/2.1.3.04-UIApplication-beginBackgroundTask-and-endB/README.md)

<a id="sw_2_1_3_05"></a>
#### [2.1.3.05 BGContinuedProcessingTask availability and limits [SDK gated]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.3-Background-work-and-suspension/2.1.3.05-BGContinuedProcessingTask-availability-and/README.md)

<a id="sw_2_1_4"></a>
### [2.1.4 Desktop helpers and launch observability](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.4-Desktop-helpers-and-launch-observability/README.md)

<a id="sw_2_1_4_01"></a>
#### [2.1.4.01 SMAppService and login item registration [macOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.4-Desktop-helpers-and-launch-observability/2.1.4.01-SMAppService-and-login-item-registration/README.md)

<a id="sw_2_1_4_02"></a>
#### [2.1.4.02 Logger and OSSignposter](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.4-Desktop-helpers-and-launch-observability/2.1.4.02-Logger-and-OSSignposter/README.md)

<a id="sw_2_1_4_03"></a>
#### [2.1.4.03 MetricKit launch and resource diagnostics [SDK gated]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.4-Desktop-helpers-and-launch-observability/2.1.4.03-MetricKit-launch-and-resource-diagnostics/README.md)

<a id="sw_2_1_4_04"></a>
#### [2.1.4.04 LaunchPhaseTrace and startup budget [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.1-App-Scene-and-Background-Lifecycle/2.1.4-Desktop-helpers-and-launch-observability/2.1.4.04-LaunchPhaseTrace-and-startup-budget/README.md)

<a id="sw_2_2"></a>
## [2.2 Declarative UI State and Observation](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/README.md)

<a id="sw_2_2_1"></a>
### [2.2.1 Observable model ownership](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.1-Observable-model-ownership/README.md)

<a id="sw_2_2_1_01"></a>
#### [2.2.1.01 @Observable and @ObservationIgnored](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.1-Observable-model-ownership/2.2.1.01-Observable-and-ObservationIgnored/README.md)

<a id="sw_2_2_1_02"></a>
#### [2.2.1.02 @State and observable reference ownership](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.1-Observable-model-ownership/2.2.1.02-State-and-observable-reference-ownership/README.md)

<a id="sw_2_2_1_03"></a>
#### [2.2.1.03 @Bindable and projected bindings](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.1-Observable-model-ownership/2.2.1.03-Bindable-and-projected-bindings/README.md)

<a id="sw_2_2_1_04"></a>
#### [2.2.1.04 @Environment and environment(_:)](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.1-Observable-model-ownership/2.2.1.04-Environment-and-environment/README.md)

<a id="sw_2_2_1_05"></a>
#### [2.2.1.05 Binding get set and transaction](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.1-Observable-model-ownership/2.2.1.05-Binding-get-set-and-transaction/README.md)

<a id="sw_2_2_2"></a>
### [2.2.2 Identity invalidation and transactions](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.2-Identity-invalidation-and-transactions/README.md)

<a id="sw_2_2_2_01"></a>
#### [2.2.2.01 View.body and dependency tracking](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.2-Identity-invalidation-and-transactions/2.2.2.01-View-body-and-dependency-tracking/README.md)

<a id="sw_2_2_2_02"></a>
#### [2.2.2.02 ForEach id and stable collection identity](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.2-Identity-invalidation-and-transactions/2.2.2.02-ForEach-id-and-stable-collection-identity/README.md)

<a id="sw_2_2_2_03"></a>
#### [2.2.2.03 EquatableView and equatable()](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.2-Identity-invalidation-and-transactions/2.2.2.03-EquatableView-and-equatable/README.md)

<a id="sw_2_2_2_04"></a>
#### [2.2.2.04 Transaction withAnimation and animation(_:value:)](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.2-Identity-invalidation-and-transactions/2.2.2.04-Transaction-withAnimation-and-animation-va/README.md)

<a id="sw_2_2_2_05"></a>
#### [2.2.2.05 RenderState and immutable view snapshots [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.2-Identity-invalidation-and-transactions/2.2.2.05-RenderState-and-immutable-view-snapshots/README.md)

<a id="sw_2_2_3"></a>
### [2.2.3 Actor isolated app state](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.3-Actor-isolated-app-state/README.md)

<a id="sw_2_2_3_01"></a>
#### [2.2.3.01 MainActorStore and explicit state transitions [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.3-Actor-isolated-app-state/2.2.3.01-MainActorStore-and-explicit-state-transiti/README.md)

<a id="sw_2_2_3_02"></a>
#### [2.2.3.02 LoadState and cancellation aware requests [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.3-Actor-isolated-app-state/2.2.3.02-LoadState-and-cancellation-aware-requests/README.md)

<a id="sw_2_2_3_03"></a>
#### [2.2.3.03 GenerationToken and stale response rejection [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.3-Actor-isolated-app-state/2.2.3.03-GenerationToken-and-stale-response-rejecti/README.md)

<a id="sw_2_2_3_04"></a>
#### [2.2.3.04 StateReducer and side effect boundaries [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.3-Actor-isolated-app-state/2.2.3.04-StateReducer-and-side-effect-boundaries/README.md)

<a id="sw_2_2_4"></a>
### [2.2.4 Compatibility and state testing](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.4-Compatibility-and-state-testing/README.md)

<a id="sw_2_2_4_01"></a>
#### [2.2.4.01 ObservableObject @Published and @StateObject](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.4-Compatibility-and-state-testing/2.2.4.01-ObservableObject-Published-and-StateObject/README.md)

<a id="sw_2_2_4_02"></a>
#### [2.2.4.02 @ObservedObject and @EnvironmentObject](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.4-Compatibility-and-state-testing/2.2.4.02-ObservedObject-and-EnvironmentObject/README.md)

<a id="sw_2_2_4_03"></a>
#### [2.2.4.03 withObservationTracking(_:onChange:)](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.4-Compatibility-and-state-testing/2.2.4.03-withObservationTracking-onChange/README.md)

<a id="sw_2_2_4_04"></a>
#### [2.2.4.04 ObservationContractTests and update counts [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.2-Declarative-UI-State-and-Observation/2.2.4-Compatibility-and-state-testing/2.2.4.04-ObservationContractTests-and-update-counts/README.md)

<a id="sw_2_3"></a>
## [2.3 Modular Architecture Navigation and Deep Links](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/README.md)

<a id="sw_2_3_1"></a>
### [2.3.1 Package and dependency boundaries](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.1-Package-and-dependency-boundaries/README.md)

<a id="sw_2_3_1_01"></a>
#### [2.3.1.01 Domain Application Infrastructure and UI modules [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.1-Package-and-dependency-boundaries/2.3.1.01-Domain-Application-Infrastructure-and-UI-m/README.md)

<a id="sw_2_3_1_02"></a>
#### [2.3.1.02 Repository protocols and dependency injection [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.1-Package-and-dependency-boundaries/2.3.1.02-Repository-protocols-and-dependency-inject/README.md)

<a id="sw_2_3_1_03"></a>
#### [2.3.1.03 MVVM model lifetime and coordinator ownership [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.1-Package-and-dependency-boundaries/2.3.1.03-MVVM-model-lifetime-and-coordinator-owners/README.md)

<a id="sw_2_3_1_04"></a>
#### [2.3.1.04 UseCase and transport independent errors [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.1-Package-and-dependency-boundaries/2.3.1.04-UseCase-and-transport-independent-errors/README.md)

<a id="sw_2_3_2"></a>
### [2.3.2 Typed navigation and presentation](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.2-Typed-navigation-and-presentation/README.md)

<a id="sw_2_3_2_01"></a>
#### [2.3.2.01 NavigationStack and NavigationPath](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.2-Typed-navigation-and-presentation/2.3.2.01-NavigationStack-and-NavigationPath/README.md)

<a id="sw_2_3_2_02"></a>
#### [2.3.2.02 navigationDestination(for:destination:)](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.2-Typed-navigation-and-presentation/2.3.2.02-navigationDestination-for-destination/README.md)

<a id="sw_2_3_2_03"></a>
#### [2.3.2.03 sheet(item:onDismiss:content:) and presentation identity](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.2-Typed-navigation-and-presentation/2.3.2.03-sheet-item-onDismiss-content-and-presentat/README.md)

<a id="sw_2_3_2_04"></a>
#### [2.3.2.04 openWindow and desktop scene routing [macOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.2-Typed-navigation-and-presentation/2.3.2.04-openWindow-and-desktop-scene-routing/README.md)

<a id="sw_2_3_2_05"></a>
#### [2.3.2.05 Route enum and NavigationCoordinator [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.2-Typed-navigation-and-presentation/2.3.2.05-Route-enum-and-NavigationCoordinator/README.md)

<a id="sw_2_3_3"></a>
### [2.3.3 External routes and authentication redirects](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.3-External-routes-and-authentication-redirec/README.md)

<a id="sw_2_3_3_01"></a>
#### [2.3.3.01 URLComponents and URLQueryItem](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.3-External-routes-and-authentication-redirec/2.3.3.01-URLComponents-and-URLQueryItem/README.md)

<a id="sw_2_3_3_02"></a>
#### [2.3.3.02 onOpenURL(perform:)](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.3-External-routes-and-authentication-redirec/2.3.3.02-onOpenURL-perform/README.md)

<a id="sw_2_3_3_03"></a>
#### [2.3.3.03 NSUserActivity and universal links](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.3-External-routes-and-authentication-redirec/2.3.3.03-NSUserActivity-and-universal-links/README.md)

<a id="sw_2_3_3_04"></a>
#### [2.3.3.04 DeepLinkParser and allowlisted routes [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.3-External-routes-and-authentication-redirec/2.3.3.04-DeepLinkParser-and-allowlisted-routes/README.md)

<a id="sw_2_3_3_05"></a>
#### [2.3.3.05 PendingRoute and authenticated navigation [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.3-External-routes-and-authentication-redirec/2.3.3.05-PendingRoute-and-authenticated-navigation/README.md)

<a id="sw_2_3_4"></a>
### [2.3.4 Restoration and architectural tests](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.4-Restoration-and-architectural-tests/README.md)

<a id="sw_2_3_4_01"></a>
#### [2.3.4.01 NavigationPath.CodableRepresentation](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.4-Restoration-and-architectural-tests/2.3.4.01-NavigationPath-CodableRepresentation/README.md)

<a id="sw_2_3_4_02"></a>
#### [2.3.4.02 RouteMigration and restoration versioning [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.4-Restoration-and-architectural-tests/2.3.4.02-RouteMigration-and-restoration-versioning/README.md)

<a id="sw_2_3_4_03"></a>
#### [2.3.4.03 NavigationContractTests and malformed URLs [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.4-Restoration-and-architectural-tests/2.3.4.03-NavigationContractTests-and-malformed-URLs/README.md)

<a id="sw_2_3_4_04"></a>
#### [2.3.4.04 ModuleDependencyTests and preview fixtures [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.3-Modular-Architecture-Navigation-and-Deep-L/2.3.4-Restoration-and-architectural-tests/2.3.4.04-ModuleDependencyTests-and-preview-fixtures/README.md)

<a id="sw_2_4"></a>
## [2.4 Rendering Performance Metal and Native View Bridges](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/README.md)

<a id="sw_2_4_1"></a>
### [2.4.1 SwiftUI rendering surfaces](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.1-SwiftUI-rendering-surfaces/README.md)

<a id="sw_2_4_1_01"></a>
#### [2.4.1.01 Canvas and GraphicsContext](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.1-SwiftUI-rendering-surfaces/2.4.1.01-Canvas-and-GraphicsContext/README.md)

<a id="sw_2_4_1_02"></a>
#### [2.4.1.02 TimelineView and animation schedules](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.1-SwiftUI-rendering-surfaces/2.4.1.02-TimelineView-and-animation-schedules/README.md)

<a id="sw_2_4_1_03"></a>
#### [2.4.1.03 drawingGroup and compositingGroup](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.1-SwiftUI-rendering-surfaces/2.4.1.03-drawingGroup-and-compositingGroup/README.md)

<a id="sw_2_4_1_04"></a>
#### [2.4.1.04 DirtyRegionPolicy and update coalescing [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.1-SwiftUI-rendering-surfaces/2.4.1.04-DirtyRegionPolicy-and-update-coalescing/README.md)

<a id="sw_2_4_2"></a>
### [2.4.2 Metal rendering ownership](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.2-Metal-rendering-ownership/README.md)

<a id="sw_2_4_2_01"></a>
#### [2.4.2.01 MTLCreateSystemDefaultDevice()](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.2-Metal-rendering-ownership/2.4.2.01-MTLCreateSystemDefaultDevice/README.md)

<a id="sw_2_4_2_02"></a>
#### [2.4.2.02 MTKView and MTKViewDelegate](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.2-Metal-rendering-ownership/2.4.2.02-MTKView-and-MTKViewDelegate/README.md)

<a id="sw_2_4_2_03"></a>
#### [2.4.2.03 MTLBuffer storage modes and CPU visibility](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.2-Metal-rendering-ownership/2.4.2.03-MTLBuffer-storage-modes-and-CPU-visibility/README.md)

<a id="sw_2_4_2_04"></a>
#### [2.4.2.04 MTLCommandQueue and MTLCommandBuffer completion](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.2-Metal-rendering-ownership/2.4.2.04-MTLCommandQueue-and-MTLCommandBuffer-compl/README.md)

<a id="sw_2_4_2_05"></a>
#### [2.4.2.05 FrameResources and bounded frames in flight [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.2-Metal-rendering-ownership/2.4.2.05-FrameResources-and-bounded-frames-in-fligh/README.md)

<a id="sw_2_4_3"></a>
### [2.4.3 UIKit and AppKit integration](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.3-UIKit-and-AppKit-integration/README.md)

<a id="sw_2_4_3_01"></a>
#### [2.4.3.01 UIViewRepresentable and makeCoordinator() [iOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.3-UIKit-and-AppKit-integration/2.4.3.01-UIViewRepresentable-and-makeCoordinator/README.md)

<a id="sw_2_4_3_02"></a>
#### [2.4.3.02 UIViewControllerRepresentable [iOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.3-UIKit-and-AppKit-integration/2.4.3.02-UIViewControllerRepresentable/README.md)

<a id="sw_2_4_3_03"></a>
#### [2.4.3.03 NSViewRepresentable [macOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.3-UIKit-and-AppKit-integration/2.4.3.03-NSViewRepresentable/README.md)

<a id="sw_2_4_3_04"></a>
#### [2.4.3.04 NSViewControllerRepresentable [macOS]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.3-UIKit-and-AppKit-integration/2.4.3.04-NSViewControllerRepresentable/README.md)

<a id="sw_2_4_3_05"></a>
#### [2.4.3.05 update dismantle and delegate ownership](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.3-UIKit-and-AppKit-integration/2.4.3.05-update-dismantle-and-delegate-ownership/README.md)

<a id="sw_2_4_4"></a>
### [2.4.4 Responsiveness and accessibility verification](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.4-Responsiveness-and-accessibility-verificat/README.md)

<a id="sw_2_4_4_01"></a>
#### [2.4.4.01 Instruments Time Profiler and animation hitches](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.4-Responsiveness-and-accessibility-verificat/2.4.4.01-Instruments-Time-Profiler-and-animation-hi/README.md)

<a id="sw_2_4_4_02"></a>
#### [2.4.4.02 os_signpost event correlation](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.4-Responsiveness-and-accessibility-verificat/2.4.4.02-os-signpost-event-correlation/README.md)

<a id="sw_2_4_4_03"></a>
#### [2.4.4.03 accessibility labels Dynamic Type and reduced motion](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.4-Responsiveness-and-accessibility-verificat/2.4.4.03-accessibility-labels-Dynamic-Type-and-redu/README.md)

<a id="sw_2_4_4_04"></a>
#### [2.4.4.04 RenderPerformanceTests and native bridge teardown [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.4-Rendering-Performance-Metal-and-Native-Vie/2.4.4-Responsiveness-and-accessibility-verificat/2.4.4.04-RenderPerformanceTests-and-native-bridge-t/README.md)

<a id="sw_2_5"></a>
## [2.5 Persistence SQLite and Secure Storage](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/README.md)

<a id="sw_2_5_1"></a>
### [2.5.1 SwiftData model and context ownership](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.1-SwiftData-model-and-context-ownership/README.md)

<a id="sw_2_5_1_01"></a>
#### [2.5.1.01 @Model and model identity](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.1-SwiftData-model-and-context-ownership/2.5.1.01-Model-and-model-identity/README.md)

<a id="sw_2_5_1_02"></a>
#### [2.5.1.02 ModelContainer and ModelConfiguration](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.1-SwiftData-model-and-context-ownership/2.5.1.02-ModelContainer-and-ModelConfiguration/README.md)

<a id="sw_2_5_1_03"></a>
#### [2.5.1.03 ModelContext fetch insert delete and save](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.1-SwiftData-model-and-context-ownership/2.5.1.03-ModelContext-fetch-insert-delete-and-save/README.md)

<a id="sw_2_5_1_04"></a>
#### [2.5.1.04 @Query FetchDescriptor and Predicate](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.1-SwiftData-model-and-context-ownership/2.5.1.04-Query-FetchDescriptor-and-Predicate/README.md)

<a id="sw_2_5_1_05"></a>
#### [2.5.1.05 @ModelActor and background persistence](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.1-SwiftData-model-and-context-ownership/2.5.1.05-ModelActor-and-background-persistence/README.md)

<a id="sw_2_5_2"></a>
### [2.5.2 SQLite connection and statement lifecycle](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.2-SQLite-connection-and-statement-lifecycle/README.md)

<a id="sw_2_5_2_01"></a>
#### [2.5.2.01 sqlite3_open_v2 and sqlite3_close_v2](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.2-SQLite-connection-and-statement-lifecycle/2.5.2.01-sqlite3-open-v2-and-sqlite3-close-v2/README.md)

<a id="sw_2_5_2_02"></a>
#### [2.5.2.02 sqlite3_prepare_v3 and sqlite3_finalize](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.2-SQLite-connection-and-statement-lifecycle/2.5.2.02-sqlite3-prepare-v3-and-sqlite3-finalize/README.md)

<a id="sw_2_5_2_03"></a>
#### [2.5.2.03 sqlite3_bind functions and SQLITE_TRANSIENT](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.2-SQLite-connection-and-statement-lifecycle/2.5.2.03-sqlite3-bind-functions-and-SQLITE-TRANSIEN/README.md)

<a id="sw_2_5_2_04"></a>
#### [2.5.2.04 sqlite3_step and sqlite3_column functions](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.2-SQLite-connection-and-statement-lifecycle/2.5.2.04-sqlite3-step-and-sqlite3-column-functions/README.md)

<a id="sw_2_5_2_05"></a>
#### [2.5.2.05 sqlite3_reset and sqlite3_clear_bindings](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.2-SQLite-connection-and-statement-lifecycle/2.5.2.05-sqlite3-reset-and-sqlite3-clear-bindings/README.md)

<a id="sw_2_5_3"></a>
### [2.5.3 Transactions schema and contention](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.3-Transactions-schema-and-contention/README.md)

<a id="sw_2_5_3_01"></a>
#### [2.5.3.01 sqlite3_exec and transaction boundaries](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.3-Transactions-schema-and-contention/2.5.3.01-sqlite3-exec-and-transaction-boundaries/README.md)

<a id="sw_2_5_3_02"></a>
#### [2.5.3.02 sqlite3_busy_timeout and cancellation](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.3-Transactions-schema-and-contention/2.5.3.02-sqlite3-busy-timeout-and-cancellation/README.md)

<a id="sw_2_5_3_03"></a>
#### [2.5.3.03 WAL journaling checkpointing and durability](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.3-Transactions-schema-and-contention/2.5.3.03-WAL-journaling-checkpointing-and-durabilit/README.md)

<a id="sw_2_5_3_04"></a>
#### [2.5.3.04 VersionedSchema and SchemaMigrationPlan](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.3-Transactions-schema-and-contention/2.5.3.04-VersionedSchema-and-SchemaMigrationPlan/README.md)

<a id="sw_2_5_3_05"></a>
#### [2.5.3.05 MigrationFixtureTests and rollback recovery [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.3-Transactions-schema-and-contention/2.5.3.05-MigrationFixtureTests-and-rollback-recover/README.md)

<a id="sw_2_5_4"></a>
### [2.5.4 Keychain ownership and access control](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.4-Keychain-ownership-and-access-control/README.md)

<a id="sw_2_5_4_01"></a>
#### [2.5.4.01 SecItemAdd and SecItemCopyMatching](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.4-Keychain-ownership-and-access-control/2.5.4.01-SecItemAdd-and-SecItemCopyMatching/README.md)

<a id="sw_2_5_4_02"></a>
#### [2.5.4.02 SecItemUpdate and SecItemDelete](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.4-Keychain-ownership-and-access-control/2.5.4.02-SecItemUpdate-and-SecItemDelete/README.md)

<a id="sw_2_5_4_03"></a>
#### [2.5.4.03 kSecAttrAccessible and access groups](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.4-Keychain-ownership-and-access-control/2.5.4.03-kSecAttrAccessible-and-access-groups/README.md)

<a id="sw_2_5_4_04"></a>
#### [2.5.4.04 SecAccessControlCreateWithFlags](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.4-Keychain-ownership-and-access-control/2.5.4.04-SecAccessControlCreateWithFlags/README.md)

<a id="sw_2_5_4_05"></a>
#### [2.5.4.05 KeychainTokenStore and typed status errors [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.4-Keychain-ownership-and-access-control/2.5.4.05-KeychainTokenStore-and-typed-status-errors/README.md)

<a id="sw_2_5_5"></a>
### [2.5.5 Files and persistent data protection](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.5-Files-and-persistent-data-protection/README.md)

<a id="sw_2_5_5_01"></a>
#### [2.5.5.01 FileManager container URLs and app groups](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.5-Files-and-persistent-data-protection/2.5.5.01-FileManager-container-URLs-and-app-groups/README.md)

<a id="sw_2_5_5_02"></a>
#### [2.5.5.02 Data.write(to:options:) and atomic replacement](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.5-Files-and-persistent-data-protection/2.5.5.02-Data-write-to-options-and-atomic-replaceme/README.md)

<a id="sw_2_5_5_03"></a>
#### [2.5.5.03 file protection classes and backup exclusion](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.5-Files-and-persistent-data-protection/2.5.5.03-file-protection-classes-and-backup-exclusi/README.md)

<a id="sw_2_5_5_04"></a>
#### [2.5.5.04 PersistenceContractTests and secret redaction [design]](Reference/02-Native-App-Architecture-and-UI-Engineering/2.5-Persistence-SQLite-and-Secure-Storage/2.5.5-Files-and-persistent-data-protection/2.5.5.04-PersistenceContractTests-and-secret-redact/README.md)

<a id="sw_03"></a>
# [Pillar 03 Remote Server Integration and Network Layer Architecture](Reference/03-Remote-Server-Integration-and-Network-Laye/README.md)

<a id="sw_3_1"></a>
## [3.1 HTTP REST Client Engine and Request Lifecycles](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/README.md)

<a id="sw_3_1_1"></a>
### [3.1.1 Requests sessions and transfer ownership](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.1-Requests-sessions-and-transfer-ownership/README.md)

<a id="sw_3_1_1_01"></a>
#### [3.1.1.01 URLRequest headers body and HTTP method](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.1-Requests-sessions-and-transfer-ownership/3.1.1.01-URLRequest-headers-body-and-HTTP-method/README.md)

<a id="sw_3_1_1_02"></a>
#### [3.1.1.02 URLSessionConfiguration default ephemeral and background](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.1-Requests-sessions-and-transfer-ownership/3.1.1.02-URLSessionConfiguration-default-ephemeral/README.md)

<a id="sw_3_1_1_03"></a>
#### [3.1.1.03 URLSession.data(for:delegate:)](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.1-Requests-sessions-and-transfer-ownership/3.1.1.03-URLSession-data-for-delegate/README.md)

<a id="sw_3_1_1_04"></a>
#### [3.1.1.04 URLSession.upload(for:from:delegate:)](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.1-Requests-sessions-and-transfer-ownership/3.1.1.04-URLSession-upload-for-from-delegate/README.md)

<a id="sw_3_1_1_05"></a>
#### [3.1.1.05 URLSession.download(for:delegate:)](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.1-Requests-sessions-and-transfer-ownership/3.1.1.05-URLSession-download-for-delegate/README.md)

<a id="sw_3_1_2"></a>
### [3.1.2 Response contracts and caching](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.2-Response-contracts-and-caching/README.md)

<a id="sw_3_1_2_01"></a>
#### [3.1.2.01 HTTPURLResponse and bounded status handling](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.2-Response-contracts-and-caching/3.1.2.01-HTTPURLResponse-and-bounded-status-handlin/README.md)

<a id="sw_3_1_2_02"></a>
#### [3.1.2.02 URLCache and cache policy](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.2-Response-contracts-and-caching/3.1.2.02-URLCache-and-cache-policy/README.md)

<a id="sw_3_1_2_03"></a>
#### [3.1.2.03 URLSessionDelegate redirect and challenge hooks](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.2-Response-contracts-and-caching/3.1.2.03-URLSessionDelegate-redirect-and-challenge/README.md)

<a id="sw_3_1_2_04"></a>
#### [3.1.2.04 URLSessionTaskMetrics and transaction timings](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.2-Response-contracts-and-caching/3.1.2.04-URLSessionTaskMetrics-and-transaction-timi/README.md)

<a id="sw_3_1_2_05"></a>
#### [3.1.2.05 HTTPClient and typed endpoint definitions [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.2-Response-contracts-and-caching/3.1.2.05-HTTPClient-and-typed-endpoint-definitions/README.md)

<a id="sw_3_1_3"></a>
### [3.1.3 Retries deadlines and cancellation](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.3-Retries-deadlines-and-cancellation/README.md)

<a id="sw_3_1_3_01"></a>
#### [3.1.3.01 RetryPolicy and idempotency classification [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.3-Retries-deadlines-and-cancellation/3.1.3.01-RetryPolicy-and-idempotency-classification/README.md)

<a id="sw_3_1_3_02"></a>
#### [3.1.3.02 RetryAfterParser and jittered backoff [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.3-Retries-deadlines-and-cancellation/3.1.3.02-RetryAfterParser-and-jittered-backoff/README.md)

<a id="sw_3_1_3_03"></a>
#### [3.1.3.03 RequestBudget and end to end deadlines [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.3-Retries-deadlines-and-cancellation/3.1.3.03-RequestBudget-and-end-to-end-deadlines/README.md)

<a id="sw_3_1_3_04"></a>
#### [3.1.3.04 IdempotencyKey and replayable upload bodies [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.3-Retries-deadlines-and-cancellation/3.1.3.04-IdempotencyKey-and-replayable-upload-bodie/README.md)

<a id="sw_3_1_3_05"></a>
#### [3.1.3.05 RateLimiterActor and bounded admission [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.3-Retries-deadlines-and-cancellation/3.1.3.05-RateLimiterActor-and-bounded-admission/README.md)

<a id="sw_3_1_4"></a>
### [3.1.4 Deterministic transport verification](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.4-Deterministic-transport-verification/README.md)

<a id="sw_3_1_4_01"></a>
#### [3.1.4.01 URLProtocol canInit canonicalRequest startLoading stopLoading](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.4-Deterministic-transport-verification/3.1.4.01-URLProtocol-canInit-canonicalRequest-start/README.md)

<a id="sw_3_1_4_02"></a>
#### [3.1.4.02 URLSessionConfiguration.protocolClasses](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.4-Deterministic-transport-verification/3.1.4.02-URLSessionConfiguration-protocolClasses/README.md)

<a id="sw_3_1_4_03"></a>
#### [3.1.4.03 ScriptedHTTPTransport and virtual clock [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.4-Deterministic-transport-verification/3.1.4.03-ScriptedHTTPTransport-and-virtual-clock/README.md)

<a id="sw_3_1_4_04"></a>
#### [3.1.4.04 HTTPContractTests including cancellation and redirects [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.1-HTTP-REST-Client-Engine-and-Request-Lifecy/3.1.4-Deterministic-transport-verification/3.1.4.04-HTTPContractTests-including-cancellation-a/README.md)

<a id="sw_3_2"></a>
## [3.2 Serialization Codable Protobuf and Binary Payloads](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/README.md)

<a id="sw_3_2_1"></a>
### [3.2.1 Codable construction and schema errors](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.1-Codable-construction-and-schema-errors/README.md)

<a id="sw_3_2_1_01"></a>
#### [3.2.1.01 Encodable Decodable and Codable](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.1-Codable-construction-and-schema-errors/3.2.1.01-Encodable-Decodable-and-Codable/README.md)

<a id="sw_3_2_1_02"></a>
#### [3.2.1.02 CodingKeys and keyed containers](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.1-Codable-construction-and-schema-errors/3.2.1.02-CodingKeys-and-keyed-containers/README.md)

<a id="sw_3_2_1_03"></a>
#### [3.2.1.03 UnkeyedDecodingContainer and single value containers](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.1-Codable-construction-and-schema-errors/3.2.1.03-UnkeyedDecodingContainer-and-single-value/README.md)

<a id="sw_3_2_1_04"></a>
#### [3.2.1.04 DecodingError and codingPath](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.1-Codable-construction-and-schema-errors/3.2.1.04-DecodingError-and-codingPath/README.md)

<a id="sw_3_2_1_05"></a>
#### [3.2.1.05 JSONEncoder and JSONDecoder strategies](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.1-Codable-construction-and-schema-errors/3.2.1.05-JSONEncoder-and-JSONDecoder-strategies/README.md)

<a id="sw_3_2_2"></a>
### [3.2.2 Wire compatibility and resource budgets](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.2-Wire-compatibility-and-resource-budgets/README.md)

<a id="sw_3_2_2_01"></a>
#### [3.2.2.01 VersionedEnvelope and unknown field policy [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.2-Wire-compatibility-and-resource-budgets/3.2.2.01-VersionedEnvelope-and-unknown-field-policy/README.md)

<a id="sw_3_2_2_02"></a>
#### [3.2.2.02 BoundedDecoder and nesting limits [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.2-Wire-compatibility-and-resource-budgets/3.2.2.02-BoundedDecoder-and-nesting-limits/README.md)

<a id="sw_3_2_2_03"></a>
#### [3.2.2.03 NumericWireContract and integer precision [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.2-Wire-compatibility-and-resource-budgets/3.2.2.03-NumericWireContract-and-integer-precision/README.md)

<a id="sw_3_2_2_04"></a>
#### [3.2.2.04 DateWireContract and canonical timestamp handling [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.2-Wire-compatibility-and-resource-budgets/3.2.2.04-DateWireContract-and-canonical-timestamp-h/README.md)

<a id="sw_3_2_3"></a>
### [3.2.3 Protocol Buffers and generated messages](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.3-Protocol-Buffers-and-generated-messages/README.md)

<a id="sw_3_2_3_01"></a>
#### [3.2.3.01 SwiftProtobuf.Message](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.3-Protocol-Buffers-and-generated-messages/3.2.3.01-SwiftProtobuf-Message/README.md)

<a id="sw_3_2_3_02"></a>
#### [3.2.3.02 serializedData() and init(serializedBytes:)](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.3-Protocol-Buffers-and-generated-messages/3.2.3.02-serializedData-and-init-serializedBytes/README.md)

<a id="sw_3_2_3_03"></a>
#### [3.2.3.03 proto field numbers wire types and varints](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.3-Protocol-Buffers-and-generated-messages/3.2.3.03-proto-field-numbers-wire-types-and-varints/README.md)

<a id="sw_3_2_3_04"></a>
#### [3.2.3.04 oneof unknown fields and schema evolution](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.3-Protocol-Buffers-and-generated-messages/3.2.3.04-oneof-unknown-fields-and-schema-evolution/README.md)

<a id="sw_3_2_3_05"></a>
#### [3.2.3.05 ProtobufRoundTripTests and golden vectors [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.3-Protocol-Buffers-and-generated-messages/3.2.3.05-ProtobufRoundTripTests-and-golden-vectors/README.md)

<a id="sw_3_2_4"></a>
### [3.2.4 Binary encoding without layout assumptions](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.4-Binary-encoding-without-layout-assumptions/README.md)

<a id="sw_3_2_4_01"></a>
#### [3.2.4.01 ByteCursor and checked range arithmetic [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.4-Binary-encoding-without-layout-assumptions/3.2.4.01-ByteCursor-and-checked-range-arithmetic/README.md)

<a id="sw_3_2_4_02"></a>
#### [3.2.4.02 BigEndianCodec and unaligned fields [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.4-Binary-encoding-without-layout-assumptions/3.2.4.02-BigEndianCodec-and-unaligned-fields/README.md)

<a id="sw_3_2_4_03"></a>
#### [3.2.4.03 UTF8FieldValidator and bounded strings [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.4-Binary-encoding-without-layout-assumptions/3.2.4.03-UTF8FieldValidator-and-bounded-strings/README.md)

<a id="sw_3_2_4_04"></a>
#### [3.2.4.04 BinaryGoldenTests and cross language fixtures [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.2-Serialization-Codable-Protobuf-and-Binary/3.2.4-Binary-encoding-without-layout-assumptions/3.2.4.04-BinaryGoldenTests-and-cross-language-fixtu/README.md)

<a id="sw_3_3"></a>
## [3.3 WebSockets SSE and gRPC Streaming](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/README.md)

<a id="sw_3_3_1"></a>
### [3.3.1 WebSocket task lifecycle](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.1-WebSocket-task-lifecycle/README.md)

<a id="sw_3_3_1_01"></a>
#### [3.3.1.01 URLSession.webSocketTask(with:)](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.1-WebSocket-task-lifecycle/3.3.1.01-URLSession-webSocketTask-with/README.md)

<a id="sw_3_3_1_02"></a>
#### [3.3.1.02 URLSessionWebSocketTask.Message](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.1-WebSocket-task-lifecycle/3.3.1.02-URLSessionWebSocketTask-Message/README.md)

<a id="sw_3_3_1_03"></a>
#### [3.3.1.03 URLSessionWebSocketTask.send and receive](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.1-WebSocket-task-lifecycle/3.3.1.03-URLSessionWebSocketTask-send-and-receive/README.md)

<a id="sw_3_3_1_04"></a>
#### [3.3.1.04 sendPing(pongReceiveHandler:)](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.1-WebSocket-task-lifecycle/3.3.1.04-sendPing-pongReceiveHandler/README.md)

<a id="sw_3_3_1_05"></a>
#### [3.3.1.05 cancel(with:reason:) and close codes](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.1-WebSocket-task-lifecycle/3.3.1.05-cancel-with-reason-and-close-codes/README.md)

<a id="sw_3_3_2"></a>
### [3.3.2 Server sent event framing](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.2-Server-sent-event-framing/README.md)

<a id="sw_3_3_2_01"></a>
#### [3.3.2.01 URLSession.bytes(for:delegate:)](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.2-Server-sent-event-framing/3.3.2.01-URLSession-bytes-for-delegate/README.md)

<a id="sw_3_3_2_02"></a>
#### [3.3.2.02 URLSession.AsyncBytes and lines](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.2-Server-sent-event-framing/3.3.2.02-URLSession-AsyncBytes-and-lines/README.md)

<a id="sw_3_3_2_03"></a>
#### [3.3.2.03 SSEDecoder with incremental UTF8 framing [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.2-Server-sent-event-framing/3.3.2.03-SSEDecoder-with-incremental-UTF8-framing/README.md)

<a id="sw_3_3_2_04"></a>
#### [3.3.2.04 SSEReconnectState and Last Event ID [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.2-Server-sent-event-framing/3.3.2.04-SSEReconnectState-and-Last-Event-ID/README.md)

<a id="sw_3_3_2_05"></a>
#### [3.3.2.05 SSEFramingTests with every byte split [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.2-Server-sent-event-framing/3.3.2.05-SSEFramingTests-with-every-byte-split/README.md)

<a id="sw_3_3_3"></a>
### [3.3.3 gRPC Swift transport and generated clients](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.3-gRPC-Swift-transport-and-generated-clients/README.md)

<a id="sw_3_3_3_01"></a>
#### [3.3.3.01 GRPCClient and connection lifecycle [Package pinned]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.3-gRPC-Swift-transport-and-generated-clients/3.3.3.01-GRPCClient-and-connection-lifecycle/README.md)

<a id="sw_3_3_3_02"></a>
#### [3.3.3.02 HTTP2ClientTransport.Posix [Package pinned]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.3-gRPC-Swift-transport-and-generated-clients/3.3.3.02-HTTP2ClientTransport-Posix/README.md)

<a id="sw_3_3_3_03"></a>
#### [3.3.3.03 SwiftProtobuf generated RPC messages [Package pinned]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.3-gRPC-Swift-transport-and-generated-clients/3.3.3.03-SwiftProtobuf-generated-RPC-messages/README.md)

<a id="sw_3_3_3_04"></a>
#### [3.3.3.04 RPCError status metadata and deadlines [Package pinned]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.3-gRPC-Swift-transport-and-generated-clients/3.3.3.04-RPCError-status-metadata-and-deadlines/README.md)

<a id="sw_3_3_3_05"></a>
#### [3.3.3.05 GRPCStreamingAdapter and cancellation propagation [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.3-gRPC-Swift-transport-and-generated-clients/3.3.3.05-GRPCStreamingAdapter-and-cancellation-prop/README.md)

<a id="sw_3_3_4"></a>
### [3.3.4 Application stream ownership](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.4-Application-stream-ownership/README.md)

<a id="sw_3_3_4_01"></a>
#### [3.3.4.01 TransportHub actor and reconnect state [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.4-Application-stream-ownership/3.3.4.01-TransportHub-actor-and-reconnect-state/README.md)

<a id="sw_3_3_4_02"></a>
#### [3.3.4.02 NWPathMonitor and path update limitations](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.4-Application-stream-ownership/3.3.4.02-NWPathMonitor-and-path-update-limitations/README.md)

<a id="sw_3_3_4_03"></a>
#### [3.3.4.03 StreamBudget and bounded buffering [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.4-Application-stream-ownership/3.3.4.03-StreamBudget-and-bounded-buffering/README.md)

<a id="sw_3_3_4_04"></a>
#### [3.3.4.04 StreamSubscription and deterministic termination [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.4-Application-stream-ownership/3.3.4.04-StreamSubscription-and-deterministic-termi/README.md)

<a id="sw_3_3_4_05"></a>
#### [3.3.4.05 StreamContractTests and slow consumer behavior [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.3-WebSockets-SSE-and-gRPC-Streaming/3.3.4-Application-stream-ownership/3.3.4.05-StreamContractTests-and-slow-consumer-beha/README.md)

<a id="sw_3_4"></a>
## [3.4 TLS Transport Security and Authentication](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/README.md)

<a id="sw_3_4_1"></a>
### [3.4.1 System trust and optional pinning](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.1-System-trust-and-optional-pinning/README.md)

<a id="sw_3_4_1_01"></a>
#### [3.4.1.01 URLSessionDelegate authentication challenges](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.1-System-trust-and-optional-pinning/3.4.1.01-URLSessionDelegate-authentication-challeng/README.md)

<a id="sw_3_4_1_02"></a>
#### [3.4.1.02 SecTrustEvaluateWithError](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.1-System-trust-and-optional-pinning/3.4.1.02-SecTrustEvaluateWithError/README.md)

<a id="sw_3_4_1_03"></a>
#### [3.4.1.03 SecCertificateCopyData and SecKeyCopyExternalRepresentation](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.1-System-trust-and-optional-pinning/3.4.1.03-SecCertificateCopyData-and-SecKeyCopyExter/README.md)

<a id="sw_3_4_1_04"></a>
#### [3.4.1.04 PinSet and key rotation overlap [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.1-System-trust-and-optional-pinning/3.4.1.04-PinSet-and-key-rotation-overlap/README.md)

<a id="sw_3_4_1_05"></a>
#### [3.4.1.05 TrustEvaluationTests and expiry fixtures [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.1-System-trust-and-optional-pinning/3.4.1.05-TrustEvaluationTests-and-expiry-fixtures/README.md)

<a id="sw_3_4_2"></a>
### [3.4.2 App Transport Security and local exceptions](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.2-App-Transport-Security-and-local-exception/README.md)

<a id="sw_3_4_2_01"></a>
#### [3.4.2.01 NSAppTransportSecurity configuration](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.2-App-Transport-Security-and-local-exception/3.4.2.01-NSAppTransportSecurity-configuration/README.md)

<a id="sw_3_4_2_02"></a>
#### [3.4.2.02 NSAllowsLocalNetworking and scoped exceptions](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.2-App-Transport-Security-and-local-exception/3.4.2.02-NSAllowsLocalNetworking-and-scoped-excepti/README.md)

<a id="sw_3_4_2_03"></a>
#### [3.4.2.03 Network.framework NWProtocolTLS.Options](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.2-App-Transport-Security-and-local-exception/3.4.2.03-Network-framework-NWProtocolTLS-Options/README.md)

<a id="sw_3_4_2_04"></a>
#### [3.4.2.04 TLS hostname validation and trust failure propagation](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.2-App-Transport-Security-and-local-exception/3.4.2.04-TLS-hostname-validation-and-trust-failure/README.md)

<a id="sw_3_4_3"></a>
### [3.4.3 OAuth login and token refresh](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.3-OAuth-login-and-token-refresh/README.md)

<a id="sw_3_4_3_01"></a>
#### [3.4.3.01 ASWebAuthenticationSession and callback handling](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.3-OAuth-login-and-token-refresh/3.4.3.01-ASWebAuthenticationSession-and-callback-ha/README.md)

<a id="sw_3_4_3_02"></a>
#### [3.4.3.02 PKCEGenerator and state nonce validation [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.3-OAuth-login-and-token-refresh/3.4.3.02-PKCEGenerator-and-state-nonce-validation/README.md)

<a id="sw_3_4_3_03"></a>
#### [3.4.3.03 SecRandomCopyBytes and bounded random material](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.3-OAuth-login-and-token-refresh/3.4.3.03-SecRandomCopyBytes-and-bounded-random-mate/README.md)

<a id="sw_3_4_3_04"></a>
#### [3.4.3.04 CryptoKit.SHA256 and PKCE challenge encoding](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.3-OAuth-login-and-token-refresh/3.4.3.04-CryptoKit-SHA256-and-PKCE-challenge-encodi/README.md)

<a id="sw_3_4_3_05"></a>
#### [3.4.3.05 TokenRefreshActor and single flight refresh [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.3-OAuth-login-and-token-refresh/3.4.3.05-TokenRefreshActor-and-single-flight-refres/README.md)

<a id="sw_3_4_3_06"></a>
#### [3.4.3.06 AuthenticatedClient and one retry after refresh [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.3-OAuth-login-and-token-refresh/3.4.3.06-AuthenticatedClient-and-one-retry-after-re/README.md)

<a id="sw_3_4_3_07"></a>
#### [3.4.3.07 CredentialStore and refresh token lifecycle [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.3-OAuth-login-and-token-refresh/3.4.3.07-CredentialStore-and-refresh-token-lifecycl/README.md)

<a id="sw_3_4_4"></a>
### [3.4.4 JWT boundaries and diagnostics](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.4-JWT-boundaries-and-diagnostics/README.md)

<a id="sw_3_4_4_01"></a>
#### [3.4.4.01 JWTClaims and untrusted decoding boundaries [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.4-JWT-boundaries-and-diagnostics/3.4.4.01-JWTClaims-and-untrusted-decoding-boundarie/README.md)

<a id="sw_3_4_4_02"></a>
#### [3.4.4.02 ServerValidationContract for signature issuer audience and expiry [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.4-JWT-boundaries-and-diagnostics/3.4.4.02-ServerValidationContract-for-signature-iss/README.md)

<a id="sw_3_4_4_03"></a>
#### [3.4.4.03 AuthFailureClassifier and logout transitions [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.4-JWT-boundaries-and-diagnostics/3.4.4.03-AuthFailureClassifier-and-logout-transitio/README.md)

<a id="sw_3_4_4_04"></a>
#### [3.4.4.04 NetworkLogRedactor and private diagnostics [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.4-JWT-boundaries-and-diagnostics/3.4.4.04-NetworkLogRedactor-and-private-diagnostics/README.md)

<a id="sw_3_4_4_05"></a>
#### [3.4.4.05 AuthenticationRaceTests and refresh cancellation [design]](Reference/03-Remote-Server-Integration-and-Network-Laye/3.4-TLS-Transport-Security-and-Authentication/3.4.4-JWT-boundaries-and-diagnostics/3.4.4.05-AuthenticationRaceTests-and-refresh-cancel/README.md)

<a id="sw_04"></a>
# [Pillar 04 Local C and C++ Servers IPC and Loopback Networking](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/README.md)

<a id="sw_4_1"></a>
## [4.1 Local C and C++ Microserver Design](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/README.md)

<a id="sw_4_1_1"></a>
### [4.1.1 Socket construction and loopback binding](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.1-Socket-construction-and-loopback-binding/README.md)

<a id="sw_4_1_1_01"></a>
#### [4.1.1.01 socket bind listen and getsockname](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.1-Socket-construction-and-loopback-binding/4.1.1.01-socket-bind-listen-and-getsockname/README.md)

<a id="sw_4_1_1_02"></a>
#### [4.1.1.02 sockaddr_in and explicit 127.0.0.1 binding](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.1-Socket-construction-and-loopback-binding/4.1.1.02-sockaddr-in-and-explicit-127-0-0-1-binding/README.md)

<a id="sw_4_1_1_03"></a>
#### [4.1.1.03 accept and descriptor ownership](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.1-Socket-construction-and-loopback-binding/4.1.1.03-accept-and-descriptor-ownership/README.md)

<a id="sw_4_1_1_04"></a>
#### [4.1.1.04 fcntl O_NONBLOCK and FD_CLOEXEC](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.1-Socket-construction-and-loopback-binding/4.1.1.04-fcntl-O-NONBLOCK-and-FD-CLOEXEC/README.md)

<a id="sw_4_1_1_05"></a>
#### [4.1.1.05 setsockopt SO_NOSIGPIPE and MSG_NOSIGNAL [Platform gated]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.1-Socket-construction-and-loopback-binding/4.1.1.05-setsockopt-SO-NOSIGPIPE-and-MSG-NOSIGNAL/README.md)

<a id="sw_4_1_2"></a>
### [4.1.2 Kernel readiness and bounded connection state](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.2-Kernel-readiness-and-bounded-connection-st/README.md)

<a id="sw_4_1_2_01"></a>
#### [4.1.2.01 kqueue and kevent [Darwin]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.2-Kernel-readiness-and-bounded-connection-st/4.1.2.01-kqueue-and-kevent/README.md)

<a id="sw_4_1_2_02"></a>
#### [4.1.2.02 epoll_create1 epoll_ctl and epoll_wait [Linux backend only]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.2-Kernel-readiness-and-bounded-connection-st/4.1.2.02-epoll-create1-epoll-ctl-and-epoll-wait/README.md)

<a id="sw_4_1_2_03"></a>
#### [4.1.2.03 recv send short transfers EINTR and EAGAIN](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.2-Kernel-readiness-and-bounded-connection-st/4.1.2.03-recv-send-short-transfers-EINTR-and-EAGAIN/README.md)

<a id="sw_4_1_2_04"></a>
#### [4.1.2.04 ConnectionTable and per connection budgets [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.2-Kernel-readiness-and-bounded-connection-st/4.1.2.04-ConnectionTable-and-per-connection-budgets/README.md)

<a id="sw_4_1_2_05"></a>
#### [4.1.2.05 GracefulShutdown and listener retirement [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.2-Kernel-readiness-and-bounded-connection-st/4.1.2.05-GracefulShutdown-and-listener-retirement/README.md)

<a id="sw_4_1_3"></a>
### [4.1.3 HTTP parsing and WebSocket upgrade](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.3-HTTP-parsing-and-WebSocket-upgrade/README.md)

<a id="sw_4_1_3_01"></a>
#### [4.1.3.01 HTTP1Parser and bounded header scanning [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.3-HTTP-parsing-and-WebSocket-upgrade/4.1.3.01-HTTP1Parser-and-bounded-header-scanning/README.md)

<a id="sw_4_1_3_02"></a>
#### [4.1.3.02 ContentLengthPolicy and transfer encoding validation [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.3-HTTP-parsing-and-WebSocket-upgrade/4.1.3.02-ContentLengthPolicy-and-transfer-encoding/README.md)

<a id="sw_4_1_3_03"></a>
#### [4.1.3.03 HTTPRouter and framed response writer [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.3-HTTP-parsing-and-WebSocket-upgrade/4.1.3.03-HTTPRouter-and-framed-response-writer/README.md)

<a id="sw_4_1_3_04"></a>
#### [4.1.3.04 WebSocketHandshake and RFC 6455 masking [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.3-HTTP-parsing-and-WebSocket-upgrade/4.1.3.04-WebSocketHandshake-and-RFC-6455-masking/README.md)

<a id="sw_4_1_3_05"></a>
#### [4.1.3.05 WebSocketFrameDecoder and control frame rules [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.3-HTTP-parsing-and-WebSocket-upgrade/4.1.3.05-WebSocketFrameDecoder-and-control-frame-ru/README.md)

<a id="sw_4_1_4"></a>
### [4.1.4 Discovery authorization and Swift access](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.4-Discovery-authorization-and-Swift-access/README.md)

<a id="sw_4_1_4_01"></a>
#### [4.1.4.01 NWConnection NWEndpoint and NWParameters](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.4-Discovery-authorization-and-Swift-access/4.1.4.01-NWConnection-NWEndpoint-and-NWParameters/README.md)

<a id="sw_4_1_4_02"></a>
#### [4.1.4.02 NWConnection.start(queue:) and cancel()](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.4-Discovery-authorization-and-Swift-access/4.1.4.02-NWConnection-start-queue-and-cancel/README.md)

<a id="sw_4_1_4_03"></a>
#### [4.1.4.03 NWConnection.send(content:completion:)](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.4-Discovery-authorization-and-Swift-access/4.1.4.03-NWConnection-send-content-completion/README.md)

<a id="sw_4_1_4_04"></a>
#### [4.1.4.04 NWConnection.receive minimum and maximum lengths](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.4-Discovery-authorization-and-Swift-access/4.1.4.04-NWConnection-receive-minimum-and-maximum-l/README.md)

<a id="sw_4_1_4_05"></a>
#### [4.1.4.05 NWListener lifecycle and listener states](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.4-Discovery-authorization-and-Swift-access/4.1.4.05-NWListener-lifecycle-and-listener-states/README.md)

<a id="sw_4_1_4_06"></a>
#### [4.1.4.06 LaunchCapability and authenticated loopback requests [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.4-Discovery-authorization-and-Swift-access/4.1.4.06-LaunchCapability-and-authenticated-loopbac/README.md)

<a id="sw_4_1_4_07"></a>
#### [4.1.4.07 ReadinessHandshake and ephemeral port discovery [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.4-Discovery-authorization-and-Swift-access/4.1.4.07-ReadinessHandshake-and-ephemeral-port-disc/README.md)

<a id="sw_4_1_4_08"></a>
#### [4.1.4.08 LocalServerIntegrationTests and slow clients [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.1-Local-C-and-C-Microserver-Design/4.1.4-Discovery-authorization-and-Swift-access/4.1.4.08-LocalServerIntegrationTests-and-slow-clien/README.md)

<a id="sw_4_2"></a>
## [4.2 Unix Sockets FIFOs Shared Memory and XPC](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/README.md)

<a id="sw_4_2_1"></a>
### [4.2.1 Unix domain socket endpoints](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.1-Unix-domain-socket-endpoints/README.md)

<a id="sw_4_2_1_01"></a>
#### [4.2.1.01 AF_UNIX sockaddr_un and socketpair](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.1-Unix-domain-socket-endpoints/4.2.1.01-AF-UNIX-sockaddr-un-and-socketpair/README.md)

<a id="sw_4_2_1_02"></a>
#### [4.2.1.02 Darwin sun_len and pathname limits](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.1-Unix-domain-socket-endpoints/4.2.1.02-Darwin-sun-len-and-pathname-limits/README.md)

<a id="sw_4_2_1_03"></a>
#### [4.2.1.03 chmod umask and endpoint cleanup](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.1-Unix-domain-socket-endpoints/4.2.1.03-chmod-umask-and-endpoint-cleanup/README.md)

<a id="sw_4_2_1_04"></a>
#### [4.2.1.04 getpeereid and peer credential validation [Darwin]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.1-Unix-domain-socket-endpoints/4.2.1.04-getpeereid-and-peer-credential-validation/README.md)

<a id="sw_4_2_1_05"></a>
#### [4.2.1.05 UnixSocketTransport and app group placement [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.1-Unix-domain-socket-endpoints/4.2.1.05-UnixSocketTransport-and-app-group-placemen/README.md)

<a id="sw_4_2_2"></a>
### [4.2.2 Named pipes and FIFO semantics](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.2-Named-pipes-and-FIFO-semantics/README.md)

<a id="sw_4_2_2_01"></a>
#### [4.2.2.01 mkfifo and open O_NONBLOCK](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.2-Named-pipes-and-FIFO-semantics/4.2.2.01-mkfifo-and-open-O-NONBLOCK/README.md)

<a id="sw_4_2_2_02"></a>
#### [4.2.2.02 FIFO reader writer ordering and EOF](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.2-Named-pipes-and-FIFO-semantics/4.2.2.02-FIFO-reader-writer-ordering-and-EOF/README.md)

<a id="sw_4_2_2_03"></a>
#### [4.2.2.03 poll and DispatchSource read readiness](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.2-Named-pipes-and-FIFO-semantics/4.2.2.03-poll-and-DispatchSource-read-readiness/README.md)

<a id="sw_4_2_2_04"></a>
#### [4.2.2.04 SIGPIPE policy and broken peer handling](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.2-Named-pipes-and-FIFO-semantics/4.2.2.04-SIGPIPE-policy-and-broken-peer-handling/README.md)

<a id="sw_4_2_2_05"></a>
#### [4.2.2.05 FIFOTransport and owned path removal [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.2-Named-pipes-and-FIFO-semantics/4.2.2.05-FIFOTransport-and-owned-path-removal/README.md)

<a id="sw_4_2_3"></a>
### [4.2.3 Shared memory mapping lifecycle](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.3-Shared-memory-mapping-lifecycle/README.md)

<a id="sw_4_2_3_01"></a>
#### [4.2.3.01 shm_open ftruncate and descriptor ownership](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.3-Shared-memory-mapping-lifecycle/4.2.3.01-shm-open-ftruncate-and-descriptor-ownershi/README.md)

<a id="sw_4_2_3_02"></a>
#### [4.2.3.02 mmap protections flags and MAP_FAILED](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.3-Shared-memory-mapping-lifecycle/4.2.3.02-mmap-protections-flags-and-MAP-FAILED/README.md)

<a id="sw_4_2_3_03"></a>
#### [4.2.3.03 munmap close and shm_unlink](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.3-Shared-memory-mapping-lifecycle/4.2.3.03-munmap-close-and-shm-unlink/README.md)

<a id="sw_4_2_3_04"></a>
#### [4.2.3.04 SharedMemoryHeader and cross process layout [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.3-Shared-memory-mapping-lifecycle/4.2.3.04-SharedMemoryHeader-and-cross-process-layou/README.md)

<a id="sw_4_2_3_05"></a>
#### [4.2.3.05 SharedMemorySyncContract and capability probing [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.3-Shared-memory-mapping-lifecycle/4.2.3.05-SharedMemorySyncContract-and-capability-pr/README.md)

<a id="sw_4_2_4"></a>
### [4.2.4 App sandbox and supported service boundaries](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.4-App-sandbox-and-supported-service-boundari/README.md)

<a id="sw_4_2_4_01"></a>
#### [4.2.4.01 app group containers and entitlement checks](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.4-App-sandbox-and-supported-service-boundari/4.2.4.01-app-group-containers-and-entitlement-check/README.md)

<a id="sw_4_2_4_02"></a>
#### [4.2.4.02 NSXPCConnection NSXPCInterface and exported objects [macOS service design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.4-App-sandbox-and-supported-service-boundari/4.2.4.02-NSXPCConnection-NSXPCInterface-and-exporte/README.md)

<a id="sw_4_2_4_03"></a>
#### [4.2.4.03 XPC interruption invalidation and allowed classes [macOS service design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.4-App-sandbox-and-supported-service-boundari/4.2.4.03-XPC-interruption-invalidation-and-allowed/README.md)

<a id="sw_4_2_4_04"></a>
#### [4.2.4.04 IPCTransportSelector and iOS capability limits [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.4-App-sandbox-and-supported-service-boundari/4.2.4.04-IPCTransportSelector-and-iOS-capability-li/README.md)

<a id="sw_4_2_4_05"></a>
#### [4.2.4.05 IPCLifecycleTests and suspended peer recovery [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.2-Unix-Sockets-FIFOs-Shared-Memory-and-XPC/4.2.4-App-sandbox-and-supported-service-boundari/4.2.4.05-IPCLifecycleTests-and-suspended-peer-recov/README.md)

<a id="sw_4_3"></a>
## [4.3 Subprocess Lifecycle and Native Binary Supervision](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/README.md)

<a id="sw_4_3_1"></a>
### [4.3.1 Foundation process construction](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.1-Foundation-process-construction/README.md)

<a id="sw_4_3_1_01"></a>
#### [4.3.1.01 Process executableURL and arguments [macOS chapter scope]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.1-Foundation-process-construction/4.3.1.01-Process-executableURL-and-arguments/README.md)

<a id="sw_4_3_1_02"></a>
#### [4.3.1.02 Process environment and currentDirectoryURL [macOS chapter scope]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.1-Foundation-process-construction/4.3.1.02-Process-environment-and-currentDirectoryUR/README.md)

<a id="sw_4_3_1_03"></a>
#### [4.3.1.03 Process.run() and launch errors [macOS chapter scope]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.1-Foundation-process-construction/4.3.1.03-Process-run-and-launch-errors/README.md)

<a id="sw_4_3_1_04"></a>
#### [4.3.1.04 Bundle executable location and embedded helper lookup [macOS]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.1-Foundation-process-construction/4.3.1.04-Bundle-executable-location-and-embedded-he/README.md)

<a id="sw_4_3_1_05"></a>
#### [4.3.1.05 sandbox inheritance and helper entitlements [macOS]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.1-Foundation-process-construction/4.3.1.05-sandbox-inheritance-and-helper-entitlement/README.md)

<a id="sw_4_3_2"></a>
### [4.3.2 Termination supervision and cancellation](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.2-Termination-supervision-and-cancellation/README.md)

<a id="sw_4_3_2_01"></a>
#### [4.3.2.01 Process.terminationHandler [macOS chapter scope]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.2-Termination-supervision-and-cancellation/4.3.2.01-Process-terminationHandler/README.md)

<a id="sw_4_3_2_02"></a>
#### [4.3.2.02 terminationStatus and terminationReason [macOS chapter scope]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.2-Termination-supervision-and-cancellation/4.3.2.02-terminationStatus-and-terminationReason/README.md)

<a id="sw_4_3_2_03"></a>
#### [4.3.2.03 interrupt terminate and escalation policy [macOS chapter scope]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.2-Termination-supervision-and-cancellation/4.3.2.03-interrupt-terminate-and-escalation-policy/README.md)

<a id="sw_4_3_2_04"></a>
#### [4.3.2.04 waitpid kill and process groups [POSIX host gated]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.2-Termination-supervision-and-cancellation/4.3.2.04-waitpid-kill-and-process-groups/README.md)

<a id="sw_4_3_2_05"></a>
#### [4.3.2.05 ProcessSupervisor and exactly one terminal result [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.2-Termination-supervision-and-cancellation/4.3.2.05-ProcessSupervisor-and-exactly-one-terminal/README.md)

<a id="sw_4_3_3"></a>
### [4.3.3 Readiness and application ownership](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.3-Readiness-and-application-ownership/README.md)

<a id="sw_4_3_3_01"></a>
#### [4.3.3.01 BackendLaunchSpec and explicit argument vectors [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.3-Readiness-and-application-ownership/4.3.3.01-BackendLaunchSpec-and-explicit-argument-ve/README.md)

<a id="sw_4_3_3_02"></a>
#### [4.3.3.02 BackendReadinessProbe and startup timeout [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.3-Readiness-and-application-ownership/4.3.3.02-BackendReadinessProbe-and-startup-timeout/README.md)

<a id="sw_4_3_3_03"></a>
#### [4.3.3.03 BackendLease and app termination cleanup [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.3-Readiness-and-application-ownership/4.3.3.03-BackendLease-and-app-termination-cleanup/README.md)

<a id="sw_4_3_3_04"></a>
#### [4.3.3.04 BackendRestartPolicy and crash loop limits [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.3-Readiness-and-application-ownership/4.3.3.04-BackendRestartPolicy-and-crash-loop-limits/README.md)

<a id="sw_4_3_3_05"></a>
#### [4.3.3.05 iOS EmbeddedBackend alternative to child processes [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.3-Readiness-and-application-ownership/4.3.3.05-iOS-EmbeddedBackend-alternative-to-child-p/README.md)

<a id="sw_4_3_4"></a>
### [4.3.4 Alternative process APIs and verification](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.4-Alternative-process-APIs-and-verification/README.md)

<a id="sw_4_3_4_01"></a>
#### [4.3.4.01 posix_spawn and posix_spawn_file_actions [macOS backend scope]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.4-Alternative-process-APIs-and-verification/4.3.4.01-posix-spawn-and-posix-spawn-file-actions/README.md)

<a id="sw_4_3_4_02"></a>
#### [4.3.4.02 Subprocess.run and bounded output [Optional package pinned]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.4-Alternative-process-APIs-and-verification/4.3.4.02-Subprocess-run-and-bounded-output/README.md)

<a id="sw_4_3_4_03"></a>
#### [4.3.4.03 code signing validation and executable provenance [macOS]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.4-Alternative-process-APIs-and-verification/4.3.4.03-code-signing-validation-and-executable-pro/README.md)

<a id="sw_4_3_4_04"></a>
#### [4.3.4.04 ProcessFixtureTests for launch exit cancel and crash [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.3-Subprocess-Lifecycle-and-Native-Binary-Sup/4.3.4-Alternative-process-APIs-and-verification/4.3.4.04-ProcessFixtureTests-for-launch-exit-cancel/README.md)

<a id="sw_4_4"></a>
## [4.4 Standard Stream Redirection and Asynchronous Readers](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/README.md)

<a id="sw_4_4_1"></a>
### [4.4.1 Pipe and file handle ownership](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.1-Pipe-and-file-handle-ownership/README.md)

<a id="sw_4_4_1_01"></a>
#### [4.4.1.01 Pipe fileHandleForReading and fileHandleForWriting](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.1-Pipe-and-file-handle-ownership/4.4.1.01-Pipe-fileHandleForReading-and-fileHandleFo/README.md)

<a id="sw_4_4_1_02"></a>
#### [4.4.1.02 Process standardInput standardOutput and standardError [macOS chapter scope]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.1-Pipe-and-file-handle-ownership/4.4.1.02-Process-standardInput-standardOutput-and-s/README.md)

<a id="sw_4_4_1_03"></a>
#### [4.4.1.03 FileHandle.readabilityHandler](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.1-Pipe-and-file-handle-ownership/4.4.1.03-FileHandle-readabilityHandler/README.md)

<a id="sw_4_4_1_04"></a>
#### [4.4.1.04 FileHandle.read(upToCount:) and write(contentsOf:)](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.1-Pipe-and-file-handle-ownership/4.4.1.04-FileHandle-read-upToCount-and-write-conten/README.md)

<a id="sw_4_4_1_05"></a>
#### [4.4.1.05 FileHandle.close() and half close semantics](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.1-Pipe-and-file-handle-ownership/4.4.1.05-FileHandle-close-and-half-close-semantics/README.md)

<a id="sw_4_4_2"></a>
### [4.4.2 Nonblocking native reads](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.2-Nonblocking-native-reads/README.md)

<a id="sw_4_4_2_01"></a>
#### [4.4.2.01 read write and bounded retry loops](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.2-Nonblocking-native-reads/4.4.2.01-read-write-and-bounded-retry-loops/README.md)

<a id="sw_4_4_2_02"></a>
#### [4.4.2.02 DispatchSource.makeReadSource](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.2-Nonblocking-native-reads/4.4.2.02-DispatchSource-makeReadSource/README.md)

<a id="sw_4_4_2_03"></a>
#### [4.4.2.03 DispatchSource cancellation and descriptor close ordering](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.2-Nonblocking-native-reads/4.4.2.03-DispatchSource-cancellation-and-descriptor/README.md)

<a id="sw_4_4_2_04"></a>
#### [4.4.2.04 AsyncPipeReader and serialized descriptor ownership [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.2-Nonblocking-native-reads/4.4.2.04-AsyncPipeReader-and-serialized-descriptor/README.md)

<a id="sw_4_4_2_05"></a>
#### [4.4.2.05 AsyncStdinWriter and high water limits [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.2-Nonblocking-native-reads/4.4.2.05-AsyncStdinWriter-and-high-water-limits/README.md)

<a id="sw_4_4_3"></a>
### [4.4.3 Stream decoding and flow control](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.3-Stream-decoding-and-flow-control/README.md)

<a id="sw_4_4_3_01"></a>
#### [4.4.3.01 IncrementalUTF8Decoder and split code points [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.3-Stream-decoding-and-flow-control/4.4.3.01-IncrementalUTF8Decoder-and-split-code-poin/README.md)

<a id="sw_4_4_3_02"></a>
#### [4.4.3.02 LineFramer and binary safe capture [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.3-Stream-decoding-and-flow-control/4.4.3.02-LineFramer-and-binary-safe-capture/README.md)

<a id="sw_4_4_3_03"></a>
#### [4.4.3.03 OutputCapture and independent stdout stderr budgets [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.3-Stream-decoding-and-flow-control/4.4.3.03-OutputCapture-and-independent-stdout-stder/README.md)

<a id="sw_4_4_3_04"></a>
#### [4.4.3.04 StreamBackpressure and cancellation aware drain [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.3-Stream-decoding-and-flow-control/4.4.3.04-StreamBackpressure-and-cancellation-aware/README.md)

<a id="sw_4_4_3_05"></a>
#### [4.4.3.05 ExitAndEOFJoin and independent completion races [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.3-Stream-decoding-and-flow-control/4.4.3.05-ExitAndEOFJoin-and-independent-completion/README.md)

<a id="sw_4_4_4"></a>
### [4.4.4 Deadlock and lifecycle verification](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.4-Deadlock-and-lifecycle-verification/README.md)

<a id="sw_4_4_4_01"></a>
#### [4.4.4.01 DualPipeFloodFixture and concurrent drains [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.4-Deadlock-and-lifecycle-verification/4.4.4.01-DualPipeFloodFixture-and-concurrent-drains/README.md)

<a id="sw_4_4_4_02"></a>
#### [4.4.4.02 ChildWaitAdapter and blocking isolation [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.4-Deadlock-and-lifecycle-verification/4.4.4.02-ChildWaitAdapter-and-blocking-isolation/README.md)

<a id="sw_4_4_4_03"></a>
#### [4.4.4.03 PipeCancellationTests and late callbacks [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.4-Deadlock-and-lifecycle-verification/4.4.4.03-PipeCancellationTests-and-late-callbacks/README.md)

<a id="sw_4_4_4_04"></a>
#### [4.4.4.04 PipeMetrics and buffer accounting [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.4-Standard-Stream-Redirection-and-Asynchrono/4.4.4-Deadlock-and-lifecycle-verification/4.4.4.04-PipeMetrics-and-buffer-accounting/README.md)

<a id="sw_4_5"></a>
## [4.5 Binary Framing Ring Buffers and Real Time UI Streams](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/README.md)

<a id="sw_4_5_1"></a>
### [4.5.1 Protocol envelope and size validation](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.1-Protocol-envelope-and-size-validation/README.md)

<a id="sw_4_5_1_01"></a>
#### [4.5.1.01 FrameHeader with version kind length and sequence [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.1-Protocol-envelope-and-size-validation/4.5.1.01-FrameHeader-with-version-kind-length-and-s/README.md)

<a id="sw_4_5_1_02"></a>
#### [4.5.1.02 LengthPrefixCodec and maximum payload budget [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.1-Protocol-envelope-and-size-validation/4.5.1.02-LengthPrefixCodec-and-maximum-payload-budg/README.md)

<a id="sw_4_5_1_03"></a>
#### [4.5.1.03 FrameDecoder and partial prefix state [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.1-Protocol-envelope-and-size-validation/4.5.1.03-FrameDecoder-and-partial-prefix-state/README.md)

<a id="sw_4_5_1_04"></a>
#### [4.5.1.04 ChecksumPolicy versus authenticated integrity [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.1-Protocol-envelope-and-size-validation/4.5.1.04-ChecksumPolicy-versus-authenticated-integr/README.md)

<a id="sw_4_5_1_05"></a>
#### [4.5.1.05 ProtocolNegotiation and incompatible version errors [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.1-Protocol-envelope-and-size-validation/4.5.1.05-ProtocolNegotiation-and-incompatible-versi/README.md)

<a id="sw_4_5_2"></a>
### [4.5.2 Ring buffer storage and synchronization](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.2-Ring-buffer-storage-and-synchronization/README.md)

<a id="sw_4_5_2_01"></a>
#### [4.5.2.01 ByteRingBuffer and wraparound segments [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.2-Ring-buffer-storage-and-synchronization/4.5.2.01-ByteRingBuffer-and-wraparound-segments/README.md)

<a id="sw_4_5_2_02"></a>
#### [4.5.2.02 SPSCRing and acquire release publication [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.2-Ring-buffer-storage-and-synchronization/4.5.2.02-SPSCRing-and-acquire-release-publication/README.md)

<a id="sw_4_5_2_03"></a>
#### [4.5.2.03 CrossProcessAtomicABI and supported platform assumptions [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.2-Ring-buffer-storage-and-synchronization/4.5.2.03-CrossProcessAtomicABI-and-supported-platfo/README.md)

<a id="sw_4_5_2_04"></a>
#### [4.5.2.04 RingBackpressure and producer admission [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.2-Ring-buffer-storage-and-synchronization/4.5.2.04-RingBackpressure-and-producer-admission/README.md)

<a id="sw_4_5_2_05"></a>
#### [4.5.2.05 RingModelTests and overflow boundaries [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.2-Ring-buffer-storage-and-synchronization/4.5.2.05-RingModelTests-and-overflow-boundaries/README.md)

<a id="sw_4_5_3"></a>
### [4.5.3 Swift decoding and UI delivery](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.3-Swift-decoding-and-UI-delivery/README.md)

<a id="sw_4_5_3_01"></a>
#### [4.5.3.01 BorrowedFrame and retained storage lifetime [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.3-Swift-decoding-and-UI-delivery/4.5.3.01-BorrowedFrame-and-retained-storage-lifetim/README.md)

<a id="sw_4_5_3_02"></a>
#### [4.5.3.02 BinaryEventDecoder and alignment independent loads [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.3-Swift-decoding-and-UI-delivery/4.5.3.02-BinaryEventDecoder-and-alignment-independe/README.md)

<a id="sw_4_5_3_03"></a>
#### [4.5.3.03 UIEventCoalescer on MainActor [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.3-Swift-decoding-and-UI-delivery/4.5.3.03-UIEventCoalescer-on-MainActor/README.md)

<a id="sw_4_5_3_04"></a>
#### [4.5.3.04 FrameDropPolicy and newest state semantics [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.3-Swift-decoding-and-UI-delivery/4.5.3.04-FrameDropPolicy-and-newest-state-semantics/README.md)

<a id="sw_4_5_3_05"></a>
#### [4.5.3.05 StreamTimeline and presentation age [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.3-Swift-decoding-and-UI-delivery/4.5.3.05-StreamTimeline-and-presentation-age/README.md)

<a id="sw_4_5_4"></a>
### [4.5.4 Latency measurement and malformed inputs](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.4-Latency-measurement-and-malformed-inputs/README.md)

<a id="sw_4_5_4_01"></a>
#### [4.5.4.01 ContinuousClock and monotonic latency intervals](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.4-Latency-measurement-and-malformed-inputs/4.5.4.01-ContinuousClock-and-monotonic-latency-inte/README.md)

<a id="sw_4_5_4_02"></a>
#### [4.5.4.02 LatencyHistogram and p50 p95 p99 [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.4-Latency-measurement-and-malformed-inputs/4.5.4.02-LatencyHistogram-and-p50-p95-p99/README.md)

<a id="sw_4_5_4_03"></a>
#### [4.5.4.03 FramingFuzzHarness and bounded allocation checks [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.4-Latency-measurement-and-malformed-inputs/4.5.4.03-FramingFuzzHarness-and-bounded-allocation/README.md)

<a id="sw_4_5_4_04"></a>
#### [4.5.4.04 CrossLanguageWireTests and golden byte fixtures [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.4-Latency-measurement-and-malformed-inputs/4.5.4.04-CrossLanguageWireTests-and-golden-byte-fix/README.md)

<a id="sw_4_5_4_05"></a>
#### [4.5.4.05 ShutdownDrainTests and incomplete final frames [design]](Reference/04-Local-C-and-C-Servers-IPC-and-Loopback-Net/4.5-Binary-Framing-Ring-Buffers-and-Real-Time/4.5.4-Latency-measurement-and-malformed-inputs/4.5.4.05-ShutdownDrainTests-and-incomplete-final-fr/README.md)

<a id="sw_05"></a>
# [Pillar 05 Direct Swift C and C++ Interoperability and Native Bridges](Reference/05-Direct-Swift-C-and-C-Interoperability-and/README.md)

<a id="sw_5_1"></a>
## [5.1 C ABI Imports Opaque Handles and Ownership](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/README.md)

<a id="sw_5_1_1"></a>
### [5.1.1 Exported C contract](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.1-Exported-C-contract/README.md)

<a id="sw_5_1_1_01"></a>
#### [5.1.1.01 extern "C" and C17 public headers](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.1-Exported-C-contract/5.1.1.01-extern-C-and-C17-public-headers/README.md)

<a id="sw_5_1_1_02"></a>
#### [5.1.1.02 stdint size_t nullability and fixed width ABI fields](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.1-Exported-C-contract/5.1.1.02-stdint-size-t-nullability-and-fixed-width/README.md)

<a id="sw_5_1_1_03"></a>
#### [5.1.1.03 C enums status codes and bounded error buffers](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.1-Exported-C-contract/5.1.1.03-C-enums-status-codes-and-bounded-error-buf/README.md)

<a id="sw_5_1_1_04"></a>
#### [5.1.1.04 C allocator and deallocator pairs](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.1-Exported-C-contract/5.1.1.04-C-allocator-and-deallocator-pairs/README.md)

<a id="sw_5_1_1_05"></a>
#### [5.1.1.05 NativeApiV1 size and version negotiation [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.1-Exported-C-contract/5.1.1.05-NativeApiV1-size-and-version-negotiation/README.md)

<a id="sw_5_1_2"></a>
### [5.1.2 Clang imports and module boundaries](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.2-Clang-imports-and-module-boundaries/README.md)

<a id="sw_5_1_2_01"></a>
#### [5.1.2.01 bridging headers and import visibility](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.2-Clang-imports-and-module-boundaries/5.1.2.01-bridging-headers-and-import-visibility/README.md)

<a id="sw_5_1_2_02"></a>
#### [5.1.2.02 module.modulemap and umbrella headers](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.2-Clang-imports-and-module-boundaries/5.1.2.02-module-modulemap-and-umbrella-headers/README.md)

<a id="sw_5_1_2_03"></a>
#### [5.1.2.03 Clang module name and header search paths](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.2-Clang-imports-and-module-boundaries/5.1.2.03-Clang-module-name-and-header-search-paths/README.md)

<a id="sw_5_1_2_04"></a>
#### [5.1.2.04 OpaquePointer and imported incomplete structs](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.2-Clang-imports-and-module-boundaries/5.1.2.04-OpaquePointer-and-imported-incomplete-stru/README.md)

<a id="sw_5_1_2_05"></a>
#### [5.1.2.05 UnsafeMutableRawPointer user contexts](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.2-Clang-imports-and-module-boundaries/5.1.2.05-UnsafeMutableRawPointer-user-contexts/README.md)

<a id="sw_5_1_3"></a>
### [5.1.3 Swift wrappers around native ownership](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.3-Swift-wrappers-around-native-ownership/README.md)

<a id="sw_5_1_3_01"></a>
#### [5.1.3.01 NativeHandle create retain release and close [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.3-Swift-wrappers-around-native-ownership/5.1.3.01-NativeHandle-create-retain-release-and-clo/README.md)

<a id="sw_5_1_3_02"></a>
#### [5.1.3.02 NativeOwnedBytes and copied result ownership [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.3-Swift-wrappers-around-native-ownership/5.1.3.02-NativeOwnedBytes-and-copied-result-ownersh/README.md)

<a id="sw_5_1_3_03"></a>
#### [5.1.3.03 withCString and pointer plus count arguments](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.3-Swift-wrappers-around-native-ownership/5.1.3.03-withCString-and-pointer-plus-count-argumen/README.md)

<a id="sw_5_1_3_04"></a>
#### [5.1.3.04 Data(bytes:count:) and explicit byte copying](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.3-Swift-wrappers-around-native-ownership/5.1.3.04-Data-bytes-count-and-explicit-byte-copying/README.md)

<a id="sw_5_1_3_05"></a>
#### [5.1.3.05 NativeStatusError and errno translation [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.3-Swift-wrappers-around-native-ownership/5.1.3.05-NativeStatusError-and-errno-translation/README.md)

<a id="sw_5_1_4"></a>
### [5.1.4 Swift exports and ABI verification](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.4-Swift-exports-and-ABI-verification/README.md)

<a id="sw_5_1_4_01"></a>
#### [5.1.4.01 @c and generated C declarations [Swift 6.4+]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.4-Swift-exports-and-ABI-verification/5.1.4.01-c-and-generated-C-declarations/README.md)

<a id="sw_5_1_4_02"></a>
#### [5.1.4.02 @implementation and header defined exports [Swift 6.4+]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.4-Swift-exports-and-ABI-verification/5.1.4.02-implementation-and-header-defined-exports/README.md)

<a id="sw_5_1_4_03"></a>
#### [5.1.4.03 @_cdecl compatibility surface and underscored API limits](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.4-Swift-exports-and-ABI-verification/5.1.4.03-cdecl-compatibility-surface-and-underscore/README.md)

<a id="sw_5_1_4_04"></a>
#### [5.1.4.04 symbol visibility nm and exported symbol lists](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.4-Swift-exports-and-ABI-verification/5.1.4.04-symbol-visibility-nm-and-exported-symbol-l/README.md)

<a id="sw_5_1_4_05"></a>
#### [5.1.4.05 CABISmokeTests and no exception crossing [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.1-C-ABI-Imports-Opaque-Handles-and-Ownership/5.1.4-Swift-exports-and-ABI-verification/5.1.4.05-CABISmokeTests-and-no-exception-crossing/README.md)

<a id="sw_5_2"></a>
## [5.2 Native Swift and C++20 Interoperability](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/README.md)

<a id="sw_5_2_1"></a>
### [5.2.1 Interop compiler and import configuration](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.1-Interop-compiler-and-import-configuration/README.md)

<a id="sw_5_2_1_01"></a>
#### [5.2.1.01 -cxx-interoperability-mode=default](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.1-Interop-compiler-and-import-configuration/5.2.1.01-cxx-interoperability-mode-default/README.md)

<a id="sw_5_2_1_02"></a>
#### [5.2.1.02 SwiftSetting.interoperabilityMode(.Cxx)](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.1-Interop-compiler-and-import-configuration/5.2.1.02-SwiftSetting-interoperabilityMode-Cxx/README.md)

<a id="sw_5_2_1_03"></a>
#### [5.2.1.03 cxxLanguageStandard and -Xcc -std=c++20](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.1-Interop-compiler-and-import-configuration/5.2.1.03-cxxLanguageStandard-and-Xcc-std-c-20/README.md)

<a id="sw_5_2_1_04"></a>
#### [5.2.1.04 Clang modules versus C++20 named modules](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.1-Interop-compiler-and-import-configuration/5.2.1.04-Clang-modules-versus-C-20-named-modules/README.md)

<a id="sw_5_2_1_05"></a>
#### [5.2.1.05 CxxStdlib and consistent standard library selection](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.1-Interop-compiler-and-import-configuration/5.2.1.05-CxxStdlib-and-consistent-standard-library/README.md)

<a id="sw_5_2_2"></a>
### [5.2.2 C++ values and container ownership](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.2-C-values-and-container-ownership/README.md)

<a id="sw_5_2_2_01"></a>
#### [5.2.2.01 imported class constructors destructors and value semantics](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.2-C-values-and-container-ownership/5.2.2.01-imported-class-constructors-destructors-an/README.md)

<a id="sw_5_2_2_02"></a>
#### [5.2.2.02 copy move and returned value lifetime rules](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.2-C-values-and-container-ownership/5.2.2.02-copy-move-and-returned-value-lifetime-rule/README.md)

<a id="sw_5_2_2_03"></a>
#### [5.2.2.03 std::string and explicit Swift String conversion](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.2-C-values-and-container-ownership/5.2.2.03-std-string-and-explicit-Swift-String-conve/README.md)

<a id="sw_5_2_2_04"></a>
#### [5.2.2.04 std::vector and mutation invalidation](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.2-C-values-and-container-ownership/5.2.2.04-std-vector-and-mutation-invalidation/README.md)

<a id="sw_5_2_2_05"></a>
#### [5.2.2.05 container iteration and hidden deep copy diagnostics](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.2-C-values-and-container-ownership/5.2.2.05-container-iteration-and-hidden-deep-copy-d/README.md)

<a id="sw_5_2_3"></a>
### [5.2.3 Borrowed references and shared native objects](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.3-Borrowed-references-and-shared-native-obje/README.md)

<a id="sw_5_2_3_01"></a>
#### [5.2.3.01 const references and lifetime annotations](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.3-Borrowed-references-and-shared-native-obje/5.2.3.01-const-references-and-lifetime-annotations/README.md)

<a id="sw_5_2_3_02"></a>
#### [5.2.3.02 swift bridging annotations and imported reference types](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.3-Borrowed-references-and-shared-native-obje/5.2.3.02-swift-bridging-annotations-and-imported-re/README.md)

<a id="sw_5_2_3_03"></a>
#### [5.2.3.03 std::span and Swift Span bridging [Swift 6.4+]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.3-Borrowed-references-and-shared-native-obje/5.2.3.03-std-span-and-Swift-Span-bridging/README.md)

<a id="sw_5_2_3_04"></a>
#### [5.2.3.04 NativeSharedOwner and retain release adapters [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.3-Borrowed-references-and-shared-native-obje/5.2.3.04-NativeSharedOwner-and-retain-release-adapt/README.md)

<a id="sw_5_2_3_05"></a>
#### [5.2.3.05 BorrowedViewAudit and owner lifetime tests [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.3-Borrowed-references-and-shared-native-obje/5.2.3.05-BorrowedViewAudit-and-owner-lifetime-tests/README.md)

<a id="sw_5_2_4"></a>
### [5.2.4 Errors reverse interop and versioning](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.4-Errors-reverse-interop-and-versioning/README.md)

<a id="sw_5_2_4_01"></a>
#### [5.2.4.01 C++ exceptions and explicit noexcept bridge boundaries](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.4-Errors-reverse-interop-and-versioning/5.2.4.01-C-exceptions-and-explicit-noexcept-bridge/README.md)

<a id="sw_5_2_4_02"></a>
#### [5.2.4.02 generated Swift C++ header and exportable type constraints](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.4-Errors-reverse-interop-and-versioning/5.2.4.02-generated-Swift-C-header-and-exportable-ty/README.md)

<a id="sw_5_2_4_03"></a>
#### [5.2.4.03 -emit-clang-header-path and header include order](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.4-Errors-reverse-interop-and-versioning/5.2.4.03-emit-clang-header-path-and-header-include/README.md)

<a id="sw_5_2_4_04"></a>
#### [5.2.4.04 SwiftPM reverse interop constraints and Xcode alternatives](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.4-Errors-reverse-interop-and-versioning/5.2.4.04-SwiftPM-reverse-interop-constraints-and-Xc/README.md)

<a id="sw_5_2_4_05"></a>
#### [5.2.4.05 CxxInteropMatrixTests and ABI compatibility fixtures [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.2-Native-Swift-and-C-20-Interoperability/5.2.4-Errors-reverse-interop-and-versioning/5.2.4.05-CxxInteropMatrixTests-and-ABI-compatibilit/README.md)

<a id="sw_5_3"></a>
## [5.3 Native Callbacks Worker Threads and Swift Async Bridges](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/README.md)

<a id="sw_5_3_1"></a>
### [5.3.1 C callbacks and context ownership](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.1-C-callbacks-and-context-ownership/README.md)

<a id="sw_5_3_1_01"></a>
#### [5.3.1.01 @convention(c) and noncapturing function pointers](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.1-C-callbacks-and-context-ownership/5.3.1.01-convention-c-and-noncapturing-function-poi/README.md)

<a id="sw_5_3_1_02"></a>
#### [5.3.1.02 Unmanaged callback context handoff](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.1-C-callbacks-and-context-ownership/5.3.1.02-Unmanaged-callback-context-handoff/README.md)

<a id="sw_5_3_1_03"></a>
#### [5.3.1.03 CallbackRegistration and unregister ordering [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.1-C-callbacks-and-context-ownership/5.3.1.03-CallbackRegistration-and-unregister-orderi/README.md)

<a id="sw_5_3_1_04"></a>
#### [5.3.1.04 CallbackToken generation and stale callback rejection [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.1-C-callbacks-and-context-ownership/5.3.1.04-CallbackToken-generation-and-stale-callbac/README.md)

<a id="sw_5_3_1_05"></a>
#### [5.3.1.05 NativeWorker ownership and deterministic join [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.1-C-callbacks-and-context-ownership/5.3.1.05-NativeWorker-ownership-and-deterministic-j/README.md)

<a id="sw_5_3_2"></a>
### [5.3.2 Exactly once continuation completion](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.2-Exactly-once-continuation-completion/README.md)

<a id="sw_5_3_2_01"></a>
#### [5.3.2.01 withCheckedThrowingContinuation at native boundaries](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.2-Exactly-once-continuation-completion/5.3.2.01-withCheckedThrowingContinuation-at-native/README.md)

<a id="sw_5_3_2_02"></a>
#### [5.3.2.02 ContinuationGate with cancellation arbitration [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.2-Exactly-once-continuation-completion/5.3.2.02-ContinuationGate-with-cancellation-arbitra/README.md)

<a id="sw_5_3_2_03"></a>
#### [5.3.2.03 ImmediateCompletionFixture and synchronous callback races [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.2-Exactly-once-continuation-completion/5.3.2.03-ImmediateCompletionFixture-and-synchronous/README.md)

<a id="sw_5_3_2_04"></a>
#### [5.3.2.04 CancellationBeforeRegistrationFixture [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.2-Exactly-once-continuation-completion/5.3.2.04-CancellationBeforeRegistrationFixture/README.md)

<a id="sw_5_3_2_05"></a>
#### [5.3.2.05 NativeErrorMapping and asynchronous completion [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.2-Exactly-once-continuation-completion/5.3.2.05-NativeErrorMapping-and-asynchronous-comple/README.md)

<a id="sw_5_3_3"></a>
### [5.3.3 Streaming callbacks and actor hops](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.3-Streaming-callbacks-and-actor-hops/README.md)

<a id="sw_5_3_3_01"></a>
#### [5.3.3.01 AsyncThrowingStream.Continuation bufferingPolicy](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.3-Streaming-callbacks-and-actor-hops/5.3.3.01-AsyncThrowingStream-Continuation-buffering/README.md)

<a id="sw_5_3_3_02"></a>
#### [5.3.3.02 yield result finish and onTermination](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.3-Streaming-callbacks-and-actor-hops/5.3.3.02-yield-result-finish-and-onTermination/README.md)

<a id="sw_5_3_3_03"></a>
#### [5.3.3.03 NativeStreamAdapter and callback thread isolation [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.3-Streaming-callbacks-and-actor-hops/5.3.3.03-NativeStreamAdapter-and-callback-thread-is/README.md)

<a id="sw_5_3_3_04"></a>
#### [5.3.3.04 MainActorEventSink and UI ownership [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.3-Streaming-callbacks-and-actor-hops/5.3.3.04-MainActorEventSink-and-UI-ownership/README.md)

<a id="sw_5_3_3_05"></a>
#### [5.3.3.05 BoundedCallbackQueue and dropped event metrics [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.3-Streaming-callbacks-and-actor-hops/5.3.3.05-BoundedCallbackQueue-and-dropped-event-met/README.md)

<a id="sw_5_3_4"></a>
### [5.3.4 Teardown ordering and verification](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.4-Teardown-ordering-and-verification/README.md)

<a id="sw_5_3_4_01"></a>
#### [5.3.4.01 CallbackQuiescence and no callbacks after release [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.4-Teardown-ordering-and-verification/5.3.4.01-CallbackQuiescence-and-no-callbacks-after/README.md)

<a id="sw_5_3_4_02"></a>
#### [5.3.4.02 WorkerShutdown without callback lock inversion [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.4-Teardown-ordering-and-verification/5.3.4.02-WorkerShutdown-without-callback-lock-inver/README.md)

<a id="sw_5_3_4_03"></a>
#### [5.3.4.03 CallbackRaceTests and repeated cancellation [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.4-Teardown-ordering-and-verification/5.3.4.03-CallbackRaceTests-and-repeated-cancellatio/README.md)

<a id="sw_5_3_4_04"></a>
#### [5.3.4.04 Address Sanitizer and Thread Sanitizer boundary checks](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.4-Teardown-ordering-and-verification/5.3.4.04-Address-Sanitizer-and-Thread-Sanitizer-bou/README.md)

<a id="sw_5_3_4_05"></a>
#### [5.3.4.05 Sendable audit for native handles and context boxes](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.3-Native-Callbacks-Worker-Threads-and-Swift/5.3.4-Teardown-ordering-and-verification/5.3.4.05-Sendable-audit-for-native-handles-and-cont/README.md)

<a id="sw_5_4"></a>
## [5.4 Swift Package Manager CMake and XCFramework Distribution](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/README.md)

<a id="sw_5_4_1"></a>
### [5.4.1 Source package and mixed language targets](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.1-Source-package-and-mixed-language-targets/README.md)

<a id="sw_5_4_1_01"></a>
#### [5.4.1.01 Package.swift and swift tools version](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.1-Source-package-and-mixed-language-targets/5.4.1.01-Package-swift-and-swift-tools-version/README.md)

<a id="sw_5_4_1_02"></a>
#### [5.4.1.02 Swift C and C++ target separation](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.1-Source-package-and-mixed-language-targets/5.4.1.02-Swift-C-and-C-target-separation/README.md)

<a id="sw_5_4_1_03"></a>
#### [5.4.1.03 publicHeadersPath cSettings cxxSettings and linkerSettings](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.1-Source-package-and-mixed-language-targets/5.4.1.03-publicHeadersPath-cSettings-cxxSettings-an/README.md)

<a id="sw_5_4_1_04"></a>
#### [5.4.1.04 cLanguageStandard .c17 and cxxLanguageStandard .cxx20](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.1-Source-package-and-mixed-language-targets/5.4.1.04-cLanguageStandard-c17-and-cxxLanguageStand/README.md)

<a id="sw_5_4_1_05"></a>
#### [5.4.1.05 binaryTarget and artifact checksums](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.1-Source-package-and-mixed-language-targets/5.4.1.05-binaryTarget-and-artifact-checksums/README.md)

<a id="sw_5_4_2"></a>
### [5.4.2 CMake and compiler contract](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.2-CMake-and-compiler-contract/README.md)

<a id="sw_5_4_2_01"></a>
#### [5.4.2.01 CMAKE_OSX_SYSROOT and platform SDK selection](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.2-CMake-and-compiler-contract/5.4.2.01-CMAKE-OSX-SYSROOT-and-platform-SDK-selecti/README.md)

<a id="sw_5_4_2_02"></a>
#### [5.4.2.02 CMAKE_OSX_ARCHITECTURES and deployment targets](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.2-CMake-and-compiler-contract/5.4.2.02-CMAKE-OSX-ARCHITECTURES-and-deployment-tar/README.md)

<a id="sw_5_4_2_03"></a>
#### [5.4.2.03 CMakePresets and reproducible native configurations](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.2-CMake-and-compiler-contract/5.4.2.03-CMakePresets-and-reproducible-native-confi/README.md)

<a id="sw_5_4_2_04"></a>
#### [5.4.2.04 visibility compile definitions and transitive linkage](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.2-CMake-and-compiler-contract/5.4.2.04-visibility-compile-definitions-and-transit/README.md)

<a id="sw_5_4_2_05"></a>
#### [5.4.2.05 NativeBuildManifest and toolchain provenance [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.2-CMake-and-compiler-contract/5.4.2.05-NativeBuildManifest-and-toolchain-provenan/README.md)

<a id="sw_5_4_3"></a>
### [5.4.3 Apple archives and platform variants](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.3-Apple-archives-and-platform-variants/README.md)

<a id="sw_5_4_3_01"></a>
#### [5.4.3.01 xcodebuild archive and generic destinations](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.3-Apple-archives-and-platform-variants/5.4.3.01-xcodebuild-archive-and-generic-destination/README.md)

<a id="sw_5_4_3_02"></a>
#### [5.4.3.02 xcodebuild -create-xcframework](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.3-Apple-archives-and-platform-variants/5.4.3.02-xcodebuild-create-xcframework/README.md)

<a id="sw_5_4_3_03"></a>
#### [5.4.3.03 device simulator and macOS variant separation](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.3-Apple-archives-and-platform-variants/5.4.3.03-device-simulator-and-macOS-variant-separat/README.md)

<a id="sw_5_4_3_04"></a>
#### [5.4.3.04 lipo within one platform variant](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.3-Apple-archives-and-platform-variants/5.4.3.04-lipo-within-one-platform-variant/README.md)

<a id="sw_5_4_3_05"></a>
#### [5.4.3.05 dSYM module interfaces and BUILD_LIBRARY_FOR_DISTRIBUTION](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.3-Apple-archives-and-platform-variants/5.4.3.05-dSYM-module-interfaces-and-BUILD-LIBRARY-F/README.md)

<a id="sw_5_4_4"></a>
### [5.4.4 Packaging signing and runtime loading](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.4-Packaging-signing-and-runtime-loading/README.md)

<a id="sw_5_4_4_01"></a>
#### [5.4.4.01 install_name_tool @rpath and dynamic dependency inspection](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.4-Packaging-signing-and-runtime-loading/5.4.4.01-install-name-tool-rpath-and-dynamic-depend/README.md)

<a id="sw_5_4_4_02"></a>
#### [5.4.4.02 codesign verification and hardened runtime [macOS distribution scope]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.4-Packaging-signing-and-runtime-loading/5.4.4.02-codesign-verification-and-hardened-runtime/README.md)

<a id="sw_5_4_4_03"></a>
#### [5.4.4.03 notarization and helper embedding [macOS distribution scope]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.4-Packaging-signing-and-runtime-loading/5.4.4.03-notarization-and-helper-embedding/README.md)

<a id="sw_5_4_4_04"></a>
#### [5.4.4.04 SwiftPM compute-checksum and immutable binary releases](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.4-Packaging-signing-and-runtime-loading/5.4.4.04-SwiftPM-compute-checksum-and-immutable-bin/README.md)

<a id="sw_5_4_4_05"></a>
#### [5.4.4.05 ArtifactManifest and supported slice validation [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.4-Packaging-signing-and-runtime-loading/5.4.4.05-ArtifactManifest-and-supported-slice-valid/README.md)

<a id="sw_5_4_5"></a>
### [5.4.5 Integration testing and release acceptance](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.5-Integration-testing-and-release-acceptance/README.md)

<a id="sw_5_4_5_01"></a>
#### [5.4.5.01 swift test Swift Testing and XCTest](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.5-Integration-testing-and-release-acceptance/5.4.5.01-swift-test-Swift-Testing-and-XCTest/README.md)

<a id="sw_5_4_5_02"></a>
#### [5.4.5.02 xcodebuild test and simulator destinations](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.5-Integration-testing-and-release-acceptance/5.4.5.02-xcodebuild-test-and-simulator-destinations/README.md)

<a id="sw_5_4_5_03"></a>
#### [5.4.5.03 NativeABIContractTests and sample consumer builds [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.5-Integration-testing-and-release-acceptance/5.4.5.03-NativeABIContractTests-and-sample-consumer/README.md)

<a id="sw_5_4_5_04"></a>
#### [5.4.5.04 ConcurrencySanitizerMatrix and stress fixtures [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.5-Integration-testing-and-release-acceptance/5.4.5.04-ConcurrencySanitizerMatrix-and-stress-fixt/README.md)

<a id="sw_5_4_5_05"></a>
#### [5.4.5.05 ReleaseChecklist with dependency licenses and debug symbols [design]](Reference/05-Direct-Swift-C-and-C-Interoperability-and/5.4-Swift-Package-Manager-CMake-and-XCFramewor/5.4.5-Integration-testing-and-release-acceptance/5.4.5.05-ReleaseChecklist-with-dependency-licenses/README.md)

