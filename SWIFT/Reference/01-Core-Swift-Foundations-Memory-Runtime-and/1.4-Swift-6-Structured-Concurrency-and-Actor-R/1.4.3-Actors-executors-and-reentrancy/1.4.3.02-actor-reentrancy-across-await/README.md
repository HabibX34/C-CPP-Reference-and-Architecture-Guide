# 1.4.3.02 actor reentrancy across await

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
let candidate = try await fetch(); guard generation == ticket else { return false }
```

**Core definition:** Suspension allows other actor jobs to run. The version check prevents an older response overwriting newer state.

**Parameters return values and failures:** Capture the ticket before await and compare before commit. Isolation prevents data races but does not provide a multi-await transaction.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

