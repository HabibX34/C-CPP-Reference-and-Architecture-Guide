# 1.3 Unsafe Memory Raw Buffers and Lifetime Checked Views

[Parent index](../README.md)

Track raw storage through allocation, binding, initialization, use, deinitialization and deallocation. Allocation alone does not create String or reference-valued instances. Initialize exactly the elements that will be read; deinitialize exactly the live initialized range; pair the allocation with its matching deallocator. Moving an initialized nontrivial value transfers its lifetime and leaves its old slot uninitialized. Writing bytes over a live reference value bypasses ARC and is invalid.

Typed pointers encode an expected pointee type, not a proof of capacity, alignment or lifetime. Raw load requires valid initialized bytes, sufficient extent and proper alignment; loadUnaligned relaxes alignment for eligible bitwise values but does not fix endianness, bounds or invalid representations. Use byte assembly for hostile wire input. Never bind network bytes to an arbitrary Swift struct and read padding or reference fields.

withUnsafeBytes and withCString create scoped borrows. Their pointer parameters must not be stored, returned as durable pointers or captured by a task that outlives the closure. No borrowed pointer crosses await. When native code retains a buffer, either copy into native-owned storage or retain an explicit Swift allocation owner until native completion. Data slices can have nonzero startIndex; translate logical offsets deliberately.

Span and related nonescapable views add compiler-checked lifetime dependencies in newer compilers. They retain the need for a valid originating storage contract and do not make an arbitrary external pointer safe. Swift 6.2 and 6.4 examples are separate version-gated files, because compiler version, Swift language mode, target SDK and deployment runtime are independent constraints. Baseline recipes continue to use scoped buffer APIs with explicit ownership.

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

- [1.3.1 Typed allocation and initialization state](1.3.1-Typed-allocation-and-initialization-state/README.md)
- [1.3.2 Raw memory and binding](1.3.2-Raw-memory-and-binding/README.md)
- [1.3.3 Buffer views and temporary borrows](1.3.3-Buffer-views-and-temporary-borrows/README.md)
- [1.3.4 Foundation bytes and C strings](1.3.4-Foundation-bytes-and-C-strings/README.md)
- [1.3.5 Version gated safe memory facilities](1.3.5-Version-gated-safe-memory-facilities/README.md)
