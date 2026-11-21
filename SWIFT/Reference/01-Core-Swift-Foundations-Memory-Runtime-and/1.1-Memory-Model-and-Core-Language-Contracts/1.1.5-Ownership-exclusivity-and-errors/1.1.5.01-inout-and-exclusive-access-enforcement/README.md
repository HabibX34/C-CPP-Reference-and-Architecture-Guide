# 1.1.5.01 inout and exclusive access enforcement

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func increment(_ value: inout Int) { value += 1 }
```

**Core definition:** An inout access requires exclusive mutable access for its dynamic extent; physical implementation need not always be copy-in/copy-out.

**Parameters return values and failures:** Do not overlap accesses to the same storage through aliases. Runtime exclusivity violations can trap.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

