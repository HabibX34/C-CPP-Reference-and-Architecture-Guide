# 1.2.4.05 CF ownership annotations and allocator pairing

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
CF_RETURNS_RETAINED; CF_RETURNS_NOT_RETAINED
```

**Core definition:** Clang ownership annotations describe Core Foundation transfers and let the importer arrange managed bridging where supported.

**Parameters return values and failures:** Follow Create/Copy and annotation contracts. Pair malloc/free and framework create/release correctly; ARC cannot repair allocator mismatches.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

