# 1.4.2.03 withThrowingTaskGroup(of:returning:body:)

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
try await withThrowingTaskGroup(of: Int.self) { group in }
```

**Core definition:** A throwing group exposes child failures when results are consumed; throwing from the body cancels remaining children and waits for them.

**Parameters return values and failures:** Consume results with next or iteration. Do not silently discard child errors or assume cancellation forcibly interrupts them.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

