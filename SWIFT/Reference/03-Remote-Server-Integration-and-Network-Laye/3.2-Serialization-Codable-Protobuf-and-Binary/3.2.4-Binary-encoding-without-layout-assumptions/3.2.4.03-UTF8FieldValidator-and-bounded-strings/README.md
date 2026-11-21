# 3.2.4.03 UTF8FieldValidator and bounded strings [design]

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
String(data: field, encoding: .utf8)
```

**Core definition:** A counted UTF-8 field rejects invalid encoding and applies an explicit byte-length budget.

**Parameters return values and failures:** Do not use strlen for fields that may contain NUL. Schema policy decides whether NUL is acceptable content.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

