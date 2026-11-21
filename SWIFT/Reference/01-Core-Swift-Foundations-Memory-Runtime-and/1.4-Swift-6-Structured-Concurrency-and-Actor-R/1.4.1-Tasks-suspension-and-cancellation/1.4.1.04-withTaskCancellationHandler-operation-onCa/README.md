# 1.4.1.04 withTaskCancellationHandler(operation:onCancel:)

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
withTaskCancellationHandler(operation: { try await work() }, onCancel: { cancelNative() })
```

**Core definition:** The cancellation handler can race registration and execute concurrently with the operation; already-cancelled tasks still enter the operation.

**Parameters return values and failures:** The handler is synchronous and Sendable. Use a synchronized gate for cancellation-before-installation and exactly-once terminal ownership.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

