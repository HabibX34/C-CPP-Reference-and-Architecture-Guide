# 3.2.3.02 serializedData() and init(serializedBytes:)

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
try message.serializedData(); try MessageType(serializedBytes: bytes)
```

**Core definition:** Serialization produces owned wire bytes and the initializer parses them into a generated value.

**Parameters return values and failures:** Bound bytes and repeated-field counts. A successful parse does not validate domain constraints.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

