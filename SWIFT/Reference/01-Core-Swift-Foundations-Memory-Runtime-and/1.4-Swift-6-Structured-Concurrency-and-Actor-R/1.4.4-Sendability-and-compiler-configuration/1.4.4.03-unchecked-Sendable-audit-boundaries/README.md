# 1.4.4.03 @unchecked Sendable audit boundaries

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
final class CompletionGate<T: Sendable>: @unchecked Sendable
```

**Core definition:** The declaration asserts a synchronization invariant the compiler cannot prove. This implementation protects every mutable field with NSLock.

**Parameters return values and failures:** Resume continuations after unlocking. Audit all future fields and methods whenever the class changes.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

