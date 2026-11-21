# 1.1.6.03 Float Double and finite value validation

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
var isFinite: Bool { get }
```

**Core definition:** Floating-point inputs can represent NaN and infinities; comparisons with NaN do not behave like ordered real arithmetic.

**Parameters return values and failures:** Reject nonfinite values where the schema requires a real finite quantity. Decimal JSON and binary floating-point round trips have different precision contracts.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

