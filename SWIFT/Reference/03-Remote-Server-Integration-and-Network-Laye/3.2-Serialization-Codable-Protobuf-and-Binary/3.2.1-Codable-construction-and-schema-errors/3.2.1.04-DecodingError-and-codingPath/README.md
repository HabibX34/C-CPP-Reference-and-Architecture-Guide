# 3.2.1.04 DecodingError and codingPath

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
DecodingError.typeMismatch; .keyNotFound; .valueNotFound; .dataCorrupted
```

**Core definition:** Decoding errors identify the failing path and structural mismatch without establishing whether input is authorized.

**Parameters return values and failures:** Map to redacted domain errors. Do not log entire hostile documents or secret field values with the coding path.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

