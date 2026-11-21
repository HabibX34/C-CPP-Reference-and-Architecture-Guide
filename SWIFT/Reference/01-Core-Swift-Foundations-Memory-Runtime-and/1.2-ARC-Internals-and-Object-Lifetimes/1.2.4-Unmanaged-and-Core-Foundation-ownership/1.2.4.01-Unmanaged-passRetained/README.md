# 1.2.4.01 Unmanaged.passRetained(_:)

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
Unmanaged<CallbackContext>.passRetained(context)
```

**Core definition:** passRetained creates an unmanaged +1 claim while returning an Unmanaged handle; toOpaque removes even the generic type information.

**Parameters return values and failures:** Balance exactly once after native quiescence. An early release can leave a worker using freed context storage.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

