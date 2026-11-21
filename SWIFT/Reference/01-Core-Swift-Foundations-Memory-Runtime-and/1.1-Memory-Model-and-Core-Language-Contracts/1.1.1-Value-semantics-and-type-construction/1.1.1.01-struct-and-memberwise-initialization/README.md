# 1.1.1.01 struct and memberwise initialization

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct Record: Equatable, Sendable { var tag: UInt8; var count: UInt64 }
```

**Core definition:** Stored fields form an independent value; synthesized memberwise initialization is an implementation convenience with access control determined by the fields.

**Parameters return values and failures:** Record(tag:count:) takes both fields; mutation of a copy does not change the original. Reference-valued fields can still share their referents.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

