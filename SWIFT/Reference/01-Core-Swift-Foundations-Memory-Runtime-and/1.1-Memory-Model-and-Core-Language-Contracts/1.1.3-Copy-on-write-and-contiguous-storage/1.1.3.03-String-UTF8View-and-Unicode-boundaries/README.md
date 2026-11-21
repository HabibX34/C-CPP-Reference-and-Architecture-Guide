# 1.1.3.03 String UTF8View and Unicode boundaries

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
let bytes: String.UTF8View = text.utf8
```

**Core definition:** String indices follow Unicode boundaries; UTF8View exposes encoded bytes. Grapheme count and byte count measure different quantities.

**Parameters return values and failures:** Use String(decoding:as:) for replacement decoding or String(data:encoding:) to reject invalid UTF-8. Integer offsets are not String.Index values.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

