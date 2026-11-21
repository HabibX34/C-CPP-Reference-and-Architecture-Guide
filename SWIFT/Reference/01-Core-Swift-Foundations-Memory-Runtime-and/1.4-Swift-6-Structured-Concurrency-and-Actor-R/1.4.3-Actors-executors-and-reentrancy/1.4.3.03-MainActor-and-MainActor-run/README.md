# 1.4.3.03 @MainActor and MainActor.run

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@MainActor final class Store {}; await MainActor.run { updateUI() }
```

**Core definition:** MainActor isolation confines UI mutations and serializes its isolated jobs on Apple's UI execution context.

**Parameters return values and failures:** Move CPU-heavy or blocking work to an appropriate executor. MainActor.run takes synchronous isolated work, not an arbitrary suspended transaction.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

