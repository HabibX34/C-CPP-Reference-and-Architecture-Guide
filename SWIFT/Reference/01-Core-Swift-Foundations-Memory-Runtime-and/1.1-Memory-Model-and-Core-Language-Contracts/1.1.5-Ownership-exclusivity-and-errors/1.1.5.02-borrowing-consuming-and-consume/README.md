# 1.1.5.02 borrowing consuming and consume

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func inspect<T: ~Copyable>(_ value: borrowing T); func accept<T: ~Copyable>(_ value: consuming T)
```

**Core definition:** Borrowing permits temporary use without ownership transfer; consuming passes ownership and consume ends the caller's use of that value.

**Parameters return values and failures:** A consumed noncopyable value cannot be read again without reinitialization. Borrowing does not allow a pointer to outlive its source.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

