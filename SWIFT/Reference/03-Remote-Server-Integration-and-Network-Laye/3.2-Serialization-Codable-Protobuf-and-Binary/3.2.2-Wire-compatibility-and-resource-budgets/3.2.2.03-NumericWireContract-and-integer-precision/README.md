# 3.2.2.03 NumericWireContract and integer precision [design]

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
String(largeUInt64); UInt64(decimalString)
```

**Core definition:** String-encoded large integer IDs avoid loss in peers whose JSON numbers pass through binary64 arithmetic.

**Parameters return values and failures:** Validate decimal syntax and range. Do not silently round an identifier through Double.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

