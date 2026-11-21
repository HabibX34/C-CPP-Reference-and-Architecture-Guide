# 1.1.5.03 Copyable and noncopyable types

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct Resource: ~Copyable { deinit {} }
```

**Core definition:** Suppressing implicit Copyable conformance makes ownership unique at the language level and enables deterministic teardown of resource wrappers.

**Parameters return values and failures:** Move or borrow the value deliberately. A noncopyable wrapper still needs a correct native close operation and error policy.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

