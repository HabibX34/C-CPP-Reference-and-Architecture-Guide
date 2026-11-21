# 1.1.2.03 MemoryLayout<T>.offset(of:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
public static func offset(of key: PartialKeyPath<T>) -> Int?
```

**Core definition:** An offset exists only when the key path denotes stored, directly addressable layout supported by this query.

**Parameters return values and failures:** Returns nil for unsupported/computed projections. Never force unwrap to infer foreign struct ABI offsets.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

