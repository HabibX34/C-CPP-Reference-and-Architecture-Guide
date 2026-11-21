# 1.1.6.04 checked sizes offsets and integer conversions

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func checkedByteCount(elements: Int, stride: Int) throws -> Int
```

**Core definition:** The reference implementation validates signs before multiplication and checks overflow before returning an allocation size.

**Parameters return values and failures:** Negative sizes throw negative; overflow throws overflow. Apply a resource budget even to a mathematically valid product.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

