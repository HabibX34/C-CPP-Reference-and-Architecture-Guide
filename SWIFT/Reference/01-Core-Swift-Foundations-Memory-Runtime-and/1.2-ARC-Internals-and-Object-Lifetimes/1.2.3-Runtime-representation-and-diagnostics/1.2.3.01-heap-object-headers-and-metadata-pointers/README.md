# 1.2.3.01 heap object headers and metadata pointers

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
HeapObject { HeapMetadata const *metadata; InlineRefCounts refCounts; }
```

**Core definition:** This runtime source shape explains native heap metadata and ownership bookkeeping for the pinned implementation, not a user-facing C ABI.

**Parameters return values and failures:** Never reinterpret arbitrary Swift or Objective-C instances using this shape. Architecture, optimization and runtime generation affect representation.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

