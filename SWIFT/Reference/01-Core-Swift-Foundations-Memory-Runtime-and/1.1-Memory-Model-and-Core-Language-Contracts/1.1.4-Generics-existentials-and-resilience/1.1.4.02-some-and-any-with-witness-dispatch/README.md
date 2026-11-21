# 1.1.4.02 some and any with witness dispatch

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func makeStore() -> some Store; let store: any Store
```

**Core definition:** An opaque result has one hidden concrete type chosen by its implementation. An existential erases type identity and may require indirect storage.

**Parameters return values and failures:** Use any when heterogeneous values are required. Existential dispatch and allocation depend on representation and optimization.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

