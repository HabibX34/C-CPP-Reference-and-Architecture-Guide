# 1.4.6.03 withTaskCancellationShield [Swift 6.4+]

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** Swift 6.4+

**Declaration / syntax / ABI surface**

```text
withTaskCancellationShield
```

**Core definition:** Swift 6.4 shielded scopes support narrowly bounded cleanup that must progress despite cancellation.

**Parameters return values and failures:** Use only for required release/commit steps and set an independent bound. Shielding an entire request defeats cooperative cancellation.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

