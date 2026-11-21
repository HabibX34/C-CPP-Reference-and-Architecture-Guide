# 1.4.1.06 TaskPriority TaskLocal and task inheritance

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@TaskLocal static var traceID: String?; TaskPriority
```

**Core definition:** Task locals propagate context through structured work and ordinary task inheritance; task priority influences scheduling without a hard real-time guarantee.

**Parameters return values and failures:** Do not place non-Sendable mutable state in trace context. Detached tasks need explicit context propagation.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

