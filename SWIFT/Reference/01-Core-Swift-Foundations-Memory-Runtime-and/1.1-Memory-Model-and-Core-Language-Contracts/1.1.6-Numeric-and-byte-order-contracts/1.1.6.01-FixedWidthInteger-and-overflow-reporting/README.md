# 1.1.6.01 FixedWidthInteger and overflow reporting

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func multipliedReportingOverflow(by rhs: Self) -> (partialValue: Self, overflow: Bool)
```

**Core definition:** Reporting arithmetic exposes a truncated intermediate together with an overflow flag rather than trapping.

**Parameters return values and failures:** Reject the partialValue when overflow is true. Validate signed counts before any conversion to an unsigned size.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

