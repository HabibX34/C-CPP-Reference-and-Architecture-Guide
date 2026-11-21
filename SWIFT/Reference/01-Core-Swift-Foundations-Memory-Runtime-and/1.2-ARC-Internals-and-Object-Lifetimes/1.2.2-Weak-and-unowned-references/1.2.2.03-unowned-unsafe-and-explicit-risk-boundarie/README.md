# 1.2.2.03 unowned unsafe and explicit risk boundaries

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
unowned(unsafe) var owner: Owner
```

**Core definition:** Unsafe unowned storage removes the validity check and can expose a dangling reference after destruction.

**Parameters return values and failures:** Use only with an externally proved lifetime. No error or optional reports misuse; the consequence is undefined memory access.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

