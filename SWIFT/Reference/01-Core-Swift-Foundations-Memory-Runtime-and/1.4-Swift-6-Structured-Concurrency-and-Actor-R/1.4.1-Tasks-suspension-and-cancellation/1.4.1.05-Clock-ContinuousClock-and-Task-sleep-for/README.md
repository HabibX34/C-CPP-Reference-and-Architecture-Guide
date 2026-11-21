# 1.4.1.05 Clock ContinuousClock and Task.sleep(for:)

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
try await Task.sleep(for: .milliseconds(10))
```

**Core definition:** Clock-based sleep suspends rather than blocking an executor thread; ContinuousClock is monotonic and suitable for elapsed deadlines.

**Parameters return values and failures:** Sleep throws on cancellation. Wall-clock Date is appropriate for timestamps, not stable elapsed-time budgets.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

