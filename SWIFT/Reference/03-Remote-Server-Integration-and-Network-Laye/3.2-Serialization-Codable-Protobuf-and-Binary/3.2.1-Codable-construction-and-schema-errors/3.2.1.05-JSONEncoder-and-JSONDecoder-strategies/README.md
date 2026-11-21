# 3.2.1.05 JSONEncoder and JSONDecoder strategies

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
JSONEncoder(); JSONDecoder(); decoder.dateDecodingStrategy = .iso8601
```

**Core definition:** Strategies configure dates, binary data, keys and exceptional floats for one codec instance.

**Parameters return values and failures:** Match both peers' precision/format contract. Enforce byte and semantic budgets independently of strategy selection.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

