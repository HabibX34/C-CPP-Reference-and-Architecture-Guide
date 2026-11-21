# 1.2.4.03 takeRetainedValue() and takeUnretainedValue()

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func takeRetainedValue() -> Instance; func takeUnretainedValue() -> Instance
```

**Core definition:** The retained variant consumes a transferred +1 into managed ownership; the unretained variant obtains a managed reference without consuming such a claim.

**Parameters return values and failures:** Match the producer's documented ownership. Choosing the wrong operation leaks a retain or causes premature destruction.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

