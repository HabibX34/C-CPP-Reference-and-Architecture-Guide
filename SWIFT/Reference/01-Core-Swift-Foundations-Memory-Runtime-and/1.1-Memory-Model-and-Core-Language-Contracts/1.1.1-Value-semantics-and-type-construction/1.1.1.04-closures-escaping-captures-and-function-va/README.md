# 1.1.1.04 closures escaping captures and function values

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func schedule(_ work: @escaping @Sendable () -> Void)
```

**Core definition:** Escaping closure environments can own captured values on the heap. Capturing a class strongly extends its lifetime; concurrency adds transfer constraints.

**Parameters return values and failures:** work may survive the call. Capture immutable values or isolated state; cancellation of a separate task does not erase a stored closure.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

