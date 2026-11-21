# 3.2.1.01 Encodable Decodable and Codable

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
typealias Codable = Decodable & Encodable
```

**Core definition:** Conformance defines logical encoding/decoding behavior; it does not fix a single wire format.

**Parameters return values and failures:** Choose JSON, protobuf or a binary schema explicitly. Synthesized Codable keys become a compatibility surface.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

