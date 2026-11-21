# 1.4.2.05 BoundedTaskMap and cooperative work admission [design]

[Parent index](../README.md)

**Module / library:** Swift concurrency runtime; Foundation NSLock; Testing/XCTest

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func boundedMap<T: Sendable, U: Sendable>(_ values: [T], limit: Int, operation: @escaping @Sendable (T) async throws -> U) async throws -> [U]
```

**Core definition:** The implementation seeds at most limit children and submits a replacement only after consuming a result; stored indices restore stable order.

**Parameters return values and failures:** Positive limit is required. Failure cancels siblings, and task-group scope still joins them before returning.

**Complete implementation files**

- [01-Core/Concurrency.swift](../../../../../Examples/01-Core/Concurrency.swift)

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S27](../../../../../Sources.md#s27) [S28](../../../../../Sources.md#s28)

