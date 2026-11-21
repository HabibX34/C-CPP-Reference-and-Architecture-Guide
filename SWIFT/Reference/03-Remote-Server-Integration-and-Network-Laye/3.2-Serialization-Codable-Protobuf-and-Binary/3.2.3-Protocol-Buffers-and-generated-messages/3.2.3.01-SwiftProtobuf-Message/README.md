# 3.2.3.01 SwiftProtobuf.Message

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
protocol SwiftProtobuf.Message
```

**Core definition:** Generated protobuf message types implement serialization, decoding and unknown-field behavior through the SwiftProtobuf library.

**Parameters return values and failures:** Pin the package and generator versions together. Generated code is a build artifact, not hand-maintained model logic.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

