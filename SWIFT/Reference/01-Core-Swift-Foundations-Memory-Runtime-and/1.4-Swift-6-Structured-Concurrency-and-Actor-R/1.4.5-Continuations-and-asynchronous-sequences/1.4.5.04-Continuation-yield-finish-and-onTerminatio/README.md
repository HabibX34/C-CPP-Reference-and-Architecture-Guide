# 1.4.5.04 Continuation.yield finish and onTermination

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
continuation.yield(value); continuation.finish(); continuation.onTermination = { _ in }
```

**Core definition:** yield reports enqueued, dropped or terminated outcomes; finish closes production; onTermination drives native subscription cleanup.

**Parameters return values and failures:** Teardown can race callbacks. Keep the context alive until unregister and join guarantee no further callbacks.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

