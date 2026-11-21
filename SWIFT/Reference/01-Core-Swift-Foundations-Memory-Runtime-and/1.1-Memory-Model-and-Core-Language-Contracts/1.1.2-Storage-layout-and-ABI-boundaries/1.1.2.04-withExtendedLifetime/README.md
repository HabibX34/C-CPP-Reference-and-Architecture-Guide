# 1.1.2.04 withExtendedLifetime(_:_:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
withExtendedLifetime(owner) { dependentOperation() }
```

**Core definition:** The optimizer must keep owner alive through the closure, including when dependentOperation uses only a raw pointer.

**Parameters return values and failures:** The owner is borrowed for the call. It does not transfer ownership to an asynchronous consumer after the closure returns.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

