# 1.2.3.05 Allocations Leaks and Memory Graph diagnostics

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
xcrun xctrace list templates
```

**Core definition:** Allocations reports allocation traffic, Leaks finds some unreachable cycles, and Memory Graph displays ownership edges.

**Parameters return values and failures:** Compare equivalent workloads after warm-up. Retained memory, resident memory and allocation count are distinct measurements.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

