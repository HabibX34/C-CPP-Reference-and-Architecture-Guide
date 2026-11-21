# 1.2.2.01 weak references and zeroing behavior

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
weak var owner: Owner?
```

**Core definition:** Weak storage observes destruction and produces nil once the referent is unavailable; loading a live value obtains a temporary strong reference.

**Parameters return values and failures:** Always handle nil. Weak observation is not a lock for the referent's mutable fields.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

