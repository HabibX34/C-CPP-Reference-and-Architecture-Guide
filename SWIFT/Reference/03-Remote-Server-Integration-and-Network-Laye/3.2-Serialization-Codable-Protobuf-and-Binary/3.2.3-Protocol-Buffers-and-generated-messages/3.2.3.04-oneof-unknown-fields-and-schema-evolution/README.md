# 3.2.3.04 oneof unknown fields and schema evolution

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
oneof payload; reserved 4, 7
```

**Core definition:** oneof models one active alternative; reserved field numbers prevent accidental reuse during evolution.

**Parameters return values and failures:** Older readers may preserve unknown bytes without understanding new semantics. Never reuse a removed field number.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

