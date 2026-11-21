# 1.4.1.03 Task.cancel() isCancelled and checkCancellation()

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func cancel(); static var isCancelled: Bool { get }; static func checkCancellation() throws
```

**Core definition:** Cancellation is a cooperative task flag; checkCancellation throws CancellationError when observed.

**Parameters return values and failures:** Cancel does not forcibly stop native syscalls or C workers. Propagate cancellation to the underlying resource separately.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

