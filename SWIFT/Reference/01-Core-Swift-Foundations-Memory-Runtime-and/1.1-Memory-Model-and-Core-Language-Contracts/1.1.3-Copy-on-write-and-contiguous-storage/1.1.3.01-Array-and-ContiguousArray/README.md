# 1.1.3.01 Array and ContiguousArray

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
var bytes: [UInt8] = []; var contiguous = ContiguousArray<UInt8>()
```

**Core definition:** Array provides value semantics and typically shared contiguous storage with copy-on-write; ContiguousArray avoids bridged array representations.

**Parameters return values and failures:** append may allocate and invalidate borrowed pointers. Reallocation has linear copying cost; reserve capacity only after validating the count.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

