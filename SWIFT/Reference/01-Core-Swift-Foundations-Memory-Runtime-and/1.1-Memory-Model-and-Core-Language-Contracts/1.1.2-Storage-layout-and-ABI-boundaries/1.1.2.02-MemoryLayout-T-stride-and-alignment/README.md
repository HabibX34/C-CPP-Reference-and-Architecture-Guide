# 1.1.2.02 MemoryLayout<T>.stride and alignment

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
public static var stride: Int { get }; public static var alignment: Int { get }
```

**Core definition:** Stride is the spacing of adjacent values; alignment is a required address multiple. Padding can make stride larger than size.

**Parameters return values and failures:** Use checked multiplication of count by stride; allocate with the required alignment. Neither property bounds an existing pointer.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

