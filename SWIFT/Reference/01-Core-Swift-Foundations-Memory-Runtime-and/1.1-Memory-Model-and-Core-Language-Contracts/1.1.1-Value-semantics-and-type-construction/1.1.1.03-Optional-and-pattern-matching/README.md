# 1.1.1.03 Optional and pattern matching

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
enum Optional<Wrapped> { case none; case some(Wrapped) }
```

**Core definition:** Optional models absence as a value. Spare-bit optimizations can avoid a separate discriminator for some wrapped types.

**Parameters return values and failures:** Use if let, guard let or switch. Force unwrap traps for none; absence itself is not a thrown error.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

