# 1.1.2.05 value semantics versus stack and heap placement

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct Outer { var records: [Record] }
```

**Core definition:** Value semantics describes behavior, while capture promotion, boxing, buffer sharing and optimization choose physical storage.

**Parameters return values and failures:** Measure allocations in the actual optimization configuration. A struct declaration alone does not establish stack allocation.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

