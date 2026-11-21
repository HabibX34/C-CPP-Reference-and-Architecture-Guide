# 1.1.6.02 bigEndian littleEndian and byteSwapped

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
var bigEndian: Self { get }; var littleEndian: Self { get }; var byteSwapped: Self { get }
```

**Core definition:** These operations translate integer representation relative to the target byte order; explicit byte assembly avoids alignment dependencies.

**Parameters return values and failures:** Use UInt32(bigEndian:) for a loaded network-order integer. Do not byte-swap both before and after the same conversion.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

