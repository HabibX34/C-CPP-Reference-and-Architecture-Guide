# 1.1.4.03 @frozen and library evolution

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@frozen public struct WireTag { public var rawValue: UInt32 }
```

**Core definition:** A frozen public value promises its stored layout for library evolution and can improve client specialization.

**Parameters return values and failures:** Adding or changing stored fields breaks that promise. This attribute still does not define network byte order or serialized padding.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

