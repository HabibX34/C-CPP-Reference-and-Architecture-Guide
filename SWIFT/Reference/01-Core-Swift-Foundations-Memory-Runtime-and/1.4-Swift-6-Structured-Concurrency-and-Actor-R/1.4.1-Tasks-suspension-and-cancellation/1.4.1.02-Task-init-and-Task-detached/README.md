# 1.4.1.02 Task.init and Task.detached

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
Task { try await work() }; Task.detached { try await work() }
```

**Core definition:** Task initializers create unstructured tasks; the ordinary initializer inherits relevant isolation and task context while detached work does not.

**Parameters return values and failures:** Keep the handle and observe result/errors. Neither operation automatically becomes a structured child joined by the lexical scope.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

