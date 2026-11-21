# 1.2.1.03 retain cycles across object graphs

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
weak var parent: Owner?
```

**Core definition:** A weak child-to-parent edge breaks the cycle created when the parent owns its child strongly.

**Parameters return values and failures:** Audit closures, delegates and subscriptions as additional graph edges. A cycle is a liveness leak even when all memory accesses are race-free.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

