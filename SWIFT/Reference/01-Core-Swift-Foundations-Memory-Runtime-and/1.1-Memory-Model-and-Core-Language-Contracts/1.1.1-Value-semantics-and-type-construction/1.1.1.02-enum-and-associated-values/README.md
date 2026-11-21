# 1.1.1.02 enum and associated values

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
enum Reply { case bytes([UInt8]); case failure(Int32) }
```

**Core definition:** The discriminator selects a valid payload and exhaustive switches force the caller to handle each modeled state.

**Parameters return values and failures:** Construct one case; switch binds its associated value. Native payload layout is not a stable wire tag mapping.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

