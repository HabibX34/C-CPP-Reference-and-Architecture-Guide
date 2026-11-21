# 1.4.4.05 Swift 6 language mode and complete checking

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
swiftc -swift-version 6 -strict-concurrency=complete
```

**Core definition:** Swift 6 language mode makes complete data-race checking mandatory for participating Swift code.

**Parameters return values and failures:** Foreign C/C++ code and unchecked declarations remain audit boundaries. Compile all targets, including tests, in the intended language mode.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

