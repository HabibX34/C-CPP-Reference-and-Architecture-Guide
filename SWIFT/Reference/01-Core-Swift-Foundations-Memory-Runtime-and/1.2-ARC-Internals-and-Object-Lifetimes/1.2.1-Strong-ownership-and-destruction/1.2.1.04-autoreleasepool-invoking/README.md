# 1.2.1.04 autoreleasepool(invoking:)

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
autoreleasepool { objectiveCHeavyWork() }
```

**Core definition:** An autorelease pool drains deferred Objective-C releases on exit and bounds temporary bridged-object accumulation on Apple runtimes.

**Parameters return values and failures:** It does not release ordinary strong Swift references held elsewhere. Pool scope is synchronous; do not treat it as an async lifetime boundary.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

