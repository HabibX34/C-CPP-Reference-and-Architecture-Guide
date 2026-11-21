# 1.2.3.02 inline reference counts and side tables

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
RefCounts<InlineRefCountBits>; HeapObjectSideTableEntry
```

**Core definition:** Reference count bits and side tables implement ownership states and weak-reference tracking in the runtime source.

**Parameters return values and failures:** Study the tagged source and debugger symbols. No public API promises exact field widths, bit positions or side-table allocation frequency.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

