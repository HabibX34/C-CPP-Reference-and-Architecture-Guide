# 1.2.3.03 swift_retain and swift_release implementation study

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
swift_retain; swift_release
```

**Core definition:** These are runtime implementation symbols used by generated code; optimization can combine or eliminate calls.

**Parameters return values and failures:** Do not call or link these as application APIs. Inspect emitted SIL/assembly for the actual compiler and optimization level.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

