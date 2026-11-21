# 1.4.3.05 SerialExecutor and custom executor requirements

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
protocol SerialExecutor; func enqueue(_ job: UnownedJob)
```

**Core definition:** Custom executors supply serialized execution and must run jobs with the correct executor identity and lifetime.

**Parameters return values and failures:** Never execute the same job twice or drop it. A serial DispatchQueue alone is not enough without correct executor protocol integration.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

