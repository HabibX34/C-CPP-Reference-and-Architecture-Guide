# 1.4.2.04 TaskGroup.addTask next and cancelAll

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
group.addTask { value }; try await group.next(); group.cancelAll()
```

**Core definition:** addTask admits a child, next waits for one completion, and cancelAll requests cooperative cancellation for remaining children.

**Parameters return values and failures:** Limit admission before task creation. Adding thousands of tasks and using a semaphore inside them still allocates thousands of tasks.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

