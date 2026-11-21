# 1.1.5.04 throws typed throws and Result

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation for Data and process I/O

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func parse() throws(ParseError) -> Record; Result<Record, ParseError>
```

**Core definition:** Typed throws restricts the declared failure type; Result stores a success or failure for later transport.

**Parameters return values and failures:** Propagate errors with try or exhaustively handle Result. Never translate cancellation into an ordinary successful empty result.

**Complete implementation files**

- [01-Core/Memory.swift](../../../../../Examples/01-Core/Memory.swift)

**Verification:** Run Memory.swift; copied buffers diverge independently, checked sizes reject overflow, and Unicode character counts differ from UTF-8 byte counts. Layout numbers are observations for the build target, never golden wire fixtures.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S22](../../../../../Sources.md#s22) [S23](../../../../../Sources.md#s23)

