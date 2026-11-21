# 1.2.1.02 deinit and the final release

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
deinit { print("destroy owner", name) }
```

**Core definition:** The last strong release starts destruction and releases stored strong fields. Optimized lifetime endpoints are not necessarily the last source line.

**Parameters return values and failures:** deinit cannot throw to its former owner. Use explicit close or shutdown for operations that require observable errors or async completion.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

