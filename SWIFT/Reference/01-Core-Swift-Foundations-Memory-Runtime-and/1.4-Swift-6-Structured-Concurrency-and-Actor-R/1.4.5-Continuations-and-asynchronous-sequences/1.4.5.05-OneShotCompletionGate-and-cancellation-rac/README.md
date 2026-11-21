# 1.4.5.05 OneShotCompletionGate and cancellation races [design]

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func install(_ c: CheckedContinuation<T, any Error>); func resolve(_ value: Result<T, any Error>)
```

**Core definition:** CompletionGate stores either an unresolved continuation or a terminal result, supporting callback-before-registration.

**Parameters return values and failures:** Resolve outside its lock and ignore duplicate terminal events. For cancellation, resolve failure and cancel the native operation separately.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

