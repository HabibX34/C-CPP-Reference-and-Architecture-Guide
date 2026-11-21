# 1.4.5.06 BoundedEventChannel and overflow policy [design]

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
AsyncStream(bufferingPolicy: .bufferingNewest(capacity))
```

**Core definition:** A bounded event channel needs a domain-specific overflow policy: newest state may be dropped/coalesced, but lossless commands require demand or rejection.

**Parameters return values and failures:** Count drops and expose termination. Never silently discard a transactional command under a telemetry policy.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

