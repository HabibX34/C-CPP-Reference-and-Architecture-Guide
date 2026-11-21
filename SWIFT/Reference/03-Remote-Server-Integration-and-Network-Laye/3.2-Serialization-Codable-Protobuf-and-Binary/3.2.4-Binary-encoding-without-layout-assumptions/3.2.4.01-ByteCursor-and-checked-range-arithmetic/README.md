# 3.2.4.01 ByteCursor and checked range arithmetic [design]

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
mutating func take(_ count: Int) throws -> Data
```

**Core definition:** ByteCursor uses subtraction-based extent checks before forming ranges, avoiding overflow-prone offset-plus-count tests.

**Parameters return values and failures:** Negative counts and insufficient bytes throw. Data slices can have nonzero indices, so translate from startIndex.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

