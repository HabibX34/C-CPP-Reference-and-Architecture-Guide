# 1.4.6.06 Thread Sanitizer and actor race diagnostics

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
swift test --sanitize=thread
```

**Core definition:** Thread Sanitizer detects many unsynchronized memory accesses exercised by a run; actor diagnostics validate runtime isolation assumptions in supported configurations.

**Parameters return values and failures:** Run independent ASan and TSan jobs. Missing reports do not establish correctness of unexecuted paths or undocumented foreign ABIs.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

