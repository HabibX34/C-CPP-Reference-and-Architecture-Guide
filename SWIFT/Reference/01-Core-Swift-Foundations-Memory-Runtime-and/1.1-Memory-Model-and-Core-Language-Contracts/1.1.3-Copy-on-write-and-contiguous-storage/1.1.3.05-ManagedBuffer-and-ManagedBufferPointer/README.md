# 1.1.3.05 ManagedBuffer and ManagedBufferPointer

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
ManagedBuffer<Header, Element>; ManagedBufferPointer<Header, Element>
```

**Core definition:** These types colocate a header and tail element storage, reducing allocation count while leaving initialized-element accounting to the implementation.

**Parameters return values and failures:** Track capacity separately from count. Destroy only initialized elements before releasing storage; scoped pointers must not escape.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

