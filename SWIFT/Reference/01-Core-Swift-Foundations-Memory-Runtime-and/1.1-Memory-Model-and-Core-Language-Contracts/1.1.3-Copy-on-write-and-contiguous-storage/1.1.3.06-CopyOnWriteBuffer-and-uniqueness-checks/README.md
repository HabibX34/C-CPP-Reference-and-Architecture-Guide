# 1.1.3.06 CopyOnWriteBuffer and uniqueness checks [design]

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
mutating func append(_ byte: UInt8)
```

**Core definition:** CowBytes clones private storage before mutation when another logical value shares it. The Array field may then perform its own copy-on-write.

**Parameters return values and failures:** Input is one byte; result is an independent logical value. This wrapper is deliberately not declared Sendable.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

