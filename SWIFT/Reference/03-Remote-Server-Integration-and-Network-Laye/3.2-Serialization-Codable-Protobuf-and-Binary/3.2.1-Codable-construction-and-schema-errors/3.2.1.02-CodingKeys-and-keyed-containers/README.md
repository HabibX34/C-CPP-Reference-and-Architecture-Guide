# 3.2.1.02 CodingKeys and keyed containers

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
enum CodingKeys: String, CodingKey { case identifier = "id" }
```

**Core definition:** Keyed containers map stable external field names to internal properties.

**Parameters return values and failures:** Define missing/null/default semantics; renaming a Swift property must not silently rename a persistent field.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

