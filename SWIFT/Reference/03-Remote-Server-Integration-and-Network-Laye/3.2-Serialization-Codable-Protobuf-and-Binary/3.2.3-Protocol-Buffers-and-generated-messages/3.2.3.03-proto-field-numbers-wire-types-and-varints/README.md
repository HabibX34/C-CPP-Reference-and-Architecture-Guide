# 3.2.3.03 proto field numbers wire types and varints

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
uint32 tag = (fieldNumber << 3) | wireType
```

**Core definition:** Protobuf tags select field number and wire type; varints encode base-128 groups with continuation bits.

**Parameters return values and failures:** Limit varint length and integer range. Length-delimited fields need checked sizes before allocation.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

