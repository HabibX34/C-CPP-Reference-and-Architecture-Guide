# 1.4.5.02 withCheckedThrowingContinuation(isolation:function:_:)

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
try await withCheckedThrowingContinuation { continuation in }
```

**Core definition:** The throwing bridge can resume with a value or any Error; native error codes should become owned Swift errors before callback return.

**Parameters return values and failures:** Do not retain pointers into temporary native error buffers. Resolve registration failures and immediate callbacks through the same completion gate.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

