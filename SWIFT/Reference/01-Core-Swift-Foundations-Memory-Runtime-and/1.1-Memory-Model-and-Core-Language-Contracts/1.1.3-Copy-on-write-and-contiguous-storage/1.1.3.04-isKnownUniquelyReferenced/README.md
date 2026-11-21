# 1.1.3.04 isKnownUniquelyReferenced(_:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
public func isKnownUniquelyReferenced<T>(_ object: inout T) -> Bool where T: AnyObject
```

**Core definition:** A uniqueness check can permit in-place mutation of privately held native storage under an exclusive access.

**Parameters return values and failures:** Pass the owning variable by inout. A true result is not a memory fence; concurrent access to that variable is a race.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

