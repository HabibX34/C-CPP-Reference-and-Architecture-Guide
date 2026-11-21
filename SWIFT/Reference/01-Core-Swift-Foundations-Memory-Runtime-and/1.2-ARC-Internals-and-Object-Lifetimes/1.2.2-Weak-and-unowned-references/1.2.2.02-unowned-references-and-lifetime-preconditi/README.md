# 1.2.2.02 unowned references and lifetime preconditions

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
unowned let owner: Owner
```

**Core definition:** Safe unowned references avoid optional handling when an external lifetime invariant guarantees validity; invalid access traps.

**Parameters return values and failures:** Document which object owns the lifetime. A weak reference is preferable when disappearance is an expected state.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

