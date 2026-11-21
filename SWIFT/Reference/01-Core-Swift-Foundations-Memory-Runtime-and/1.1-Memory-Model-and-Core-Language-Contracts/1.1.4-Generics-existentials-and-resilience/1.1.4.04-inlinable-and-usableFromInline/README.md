# 1.1.4.04 @inlinable and @usableFromInline

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@inlinable public func twice(_ x: Int) -> Int { x * 2 }
```

**Core definition:** An inlinable body is serialized for client optimization; referenced internals need appropriate published visibility.

**Parameters return values and failures:** Treat exposed implementation dependencies as compatibility surface. Arithmetic can trap on overflow unless the precondition or wrapping policy is explicit.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

