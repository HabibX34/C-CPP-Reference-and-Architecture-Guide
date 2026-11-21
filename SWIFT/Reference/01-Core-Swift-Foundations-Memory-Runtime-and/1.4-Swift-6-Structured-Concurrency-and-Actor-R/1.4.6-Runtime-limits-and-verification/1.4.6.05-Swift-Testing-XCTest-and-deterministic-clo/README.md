# 1.4.6.05 Swift Testing XCTest and deterministic clocks

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
import Testing; @Test func contract() async throws
```

**Core definition:** Swift Testing and XCTest run semantic assertions; injected clocks and scripted transports remove wall-time sleeps from most tests.

**Parameters return values and failures:** Test cancellation-before-installation, stale responses and bounded admission. A passing sleep-based race test is not a proof of synchronization.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

