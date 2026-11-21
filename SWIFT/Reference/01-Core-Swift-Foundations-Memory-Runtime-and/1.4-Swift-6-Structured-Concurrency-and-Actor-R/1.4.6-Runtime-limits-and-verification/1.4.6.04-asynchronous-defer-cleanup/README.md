# 1.4.6.04 asynchronous defer cleanup [Swift 6.4+]

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** Swift 6.4+

**Declaration / syntax / ABI surface**

```text
defer { await releaseAsyncResource() }
```

**Core definition:** Swift 6.4 asynchronous defer supports cleanup that itself suspends on scope exit.

**Parameters return values and failures:** Reentrancy and cleanup errors need an explicit policy. Baseline Swift 6.0 code uses explicit do/catch cleanup paths with awaited release.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

