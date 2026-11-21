# 1.4.5.01 withCheckedContinuation(isolation:function:_:)

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
await withCheckedContinuation { continuation in continuation.resume(returning: value) }
```

**Core definition:** A continuation suspends a task until one terminal resume; checked variants diagnose some double-resume and missing-resume misuse.

**Parameters return values and failures:** Every success, failure and cancellation path must resolve the same gate exactly once. Checked does not mean cancellation is automatic.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

