# 1.4.3.06 ActorTransaction with generation validation [design]

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func replace(using fetch: @Sendable () async throws -> Int) async throws -> Bool
```

**Core definition:** The reference actor assigns a ticket, suspends for work, checks cancellation, and commits only if the ticket remains current.

**Parameters return values and failures:** false means stale work was intentionally discarded; thrown errors mean the operation failed. Generation wraparound must be excluded for unbounded durable protocols.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

