# 1.4.6.02 Task.yield() and priority inversion diagnostics

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
TaskPriority; await Task.yield()
```

**Core definition:** Priority can be propagated or escalated across dependencies, but application locks and foreign blocking calls can still cause inversion.

**Parameters return values and failures:** Measure wait durations and dependency chains. Repeated yields are not a correct substitute for a readiness event.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

