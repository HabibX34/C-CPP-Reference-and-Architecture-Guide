# 3.2.1.03 UnkeyedDecodingContainer and single value containers

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
var container = try decoder.unkeyedContainer(); try decoder.singleValueContainer()
```

**Core definition:** Unkeyed and single-value containers represent arrays and scalar schemas rather than object maps.

**Parameters return values and failures:** Bound element counts and reject an unexpected shape. Advancing an unkeyed container consumes one encoded element.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

