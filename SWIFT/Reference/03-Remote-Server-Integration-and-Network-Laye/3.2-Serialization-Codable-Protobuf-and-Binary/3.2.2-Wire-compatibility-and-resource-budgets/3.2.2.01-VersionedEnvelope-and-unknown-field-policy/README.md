# 3.2.2.01 VersionedEnvelope and unknown field policy [design]

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct Envelope<Payload: Codable>: Codable { let version: Int; let payload: Payload }
```

**Core definition:** The envelope creates an explicit schema-version boundary separate from transport status.

**Parameters return values and failures:** Reject unsupported versions and document unknown-field/unknown-enum behavior. Cap payload size before decoding.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

