# 1.4.3.04 nonisolated isolated and isolated parameters

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
nonisolated func identity() -> String; func inspect(_ value: isolated StoreActor)
```

**Core definition:** A nonisolated declaration cannot freely access mutable isolated state; an isolated actor parameter borrows that actor's isolation for the call.

**Parameters return values and failures:** Avoid nonisolated(unsafe) as a routine migration escape. Cross-isolation calls still require the appropriate asynchronous boundary.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

