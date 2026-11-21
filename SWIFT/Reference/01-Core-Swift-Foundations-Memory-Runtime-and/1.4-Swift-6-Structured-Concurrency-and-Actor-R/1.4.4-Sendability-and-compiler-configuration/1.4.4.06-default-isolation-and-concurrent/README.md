# 1.4.4.06 default isolation and @concurrent [Swift 6.2+]

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** Swift 6.2+

**Declaration / syntax / ABI surface**

```text
@concurrent func compute() async -> Int
```

**Core definition:** Swift 6.2 adds explicit concurrent execution choices alongside configurable default actor isolation.

**Parameters return values and failures:** Record the target's default isolation setting. A compiler upgrade must not silently change where a previously nonisolated async helper executes.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

