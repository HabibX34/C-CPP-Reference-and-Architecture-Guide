# 1.1 Memory Model and Core Language Contracts

[Parent index](../README.md)

Value semantics is an observable independence rule, not a promise that a value lives on the stack. A struct can be a field of a heap object, an element in an Array allocation, an existential payload, or a variable captured by an escaping closure. Optimized SIL can promote, eliminate or split storage. Inspect optimized SIL and Allocations before treating a source declaration as an allocation count.

Separate four representations: logical model, native ABI layout, persistent schema and network bytes. MemoryLayout describes the selected compiler and target's native layout. Size excludes trailing padding; stride includes the spacing needed to place successive values at valid alignment. An Array buffer uses stride. Neither padding bytes nor reference representations are legitimate serialized data. Encode individual integer fields with a specified byte order and validate lengths before allocation.

Copy-on-write shares an allocation until a mutation requires independent ownership. The uniqueness predicate is useful only while the variable holding the reference is exclusively accessed. It does not fence another thread or protect escaped pointers. Keep backing storage private, clone before every mutation, and never expose an unbounded mutable borrow. An actor can own a non-Sendable buffer and publish immutable Sendable snapshots. Treat a copied Dictionary or String as logically independent even when storage remains shared.

Errors are part of representation design: validate foreign counts before converting to Int, use reporting-overflow operations for byte counts, and reject nonfinite floating-point inputs before persistence or JSON. Generic constraints determine available operations at compile time. Existential values may require boxes and witness-table dispatch; specialization and resilience settings change optimization opportunities without changing value semantics.

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

- [1.1.1 Value semantics and type construction](1.1.1-Value-semantics-and-type-construction/README.md)
- [1.1.2 Storage layout and ABI boundaries](1.1.2-Storage-layout-and-ABI-boundaries/README.md)
- [1.1.3 Copy on write and contiguous storage](1.1.3-Copy-on-write-and-contiguous-storage/README.md)
- [1.1.4 Generics existentials and resilience](1.1.4-Generics-existentials-and-resilience/README.md)
- [1.1.5 Ownership exclusivity and errors](1.1.5-Ownership-exclusivity-and-errors/README.md)
- [1.1.6 Numeric and byte order contracts](1.1.6-Numeric-and-byte-order-contracts/README.md)
