# 3.2.3.05 ProtobufRoundTripTests and golden vectors [design]

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func testProtobufGoldenVector() throws
```

**Core definition:** Golden vectors check stable field tags and cross-language parsing, while round trips check logical equality.

**Parameters return values and failures:** Include unknown fields, oneof changes, truncated varints and oversize repeated values.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

