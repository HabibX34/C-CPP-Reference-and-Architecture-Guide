# 1.1.3.02 Dictionary and Set storage behavior

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
var counts: [String: Int] = [:]; var seen: Set<String> = []
```

**Core definition:** Hashed storage uses bucket metadata and may resize on insertion. Equality and hashing costs contribute to lookup complexity.

**Parameters return values and failures:** Keys must obey equal-implies-equal-hash. Iteration order is not a persistence contract; worst-case work must still be bounded for hostile input.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

