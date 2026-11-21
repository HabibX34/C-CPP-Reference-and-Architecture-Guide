# 1.4.5.03 AsyncStream and AsyncThrowingStream

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
AsyncStream<Int>(bufferingPolicy: .bufferingNewest(32)) { continuation in }
```

**Core definition:** An async stream decouples callback production from async iteration with an explicit buffer policy.

**Parameters return values and failures:** Unbounded buffering can exhaust memory. Bounded buffering drops according to policy rather than suspending the producer.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

