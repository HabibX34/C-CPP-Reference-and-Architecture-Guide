# 1.1.2.01 MemoryLayout<T>.size

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
public static var size: Int { get }
```

**Core definition:** MemoryLayout<T>.size is the occupied byte extent excluding trailing padding; zero-size types are permitted.

**Parameters return values and failures:** Returns target-specific Int. Do not multiply size to step through typed arrays.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

