# 1.1.5.05 defer and deterministic cleanup

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
defer { releaseResource() }
```

**Core definition:** A defer runs on leaving its scope, including ordinary return and throw; multiple defers execute in reverse registration order.

**Parameters return values and failures:** Register cleanup after ownership acquisition. Defer is not guaranteed to run after process termination or a fatal trap.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

