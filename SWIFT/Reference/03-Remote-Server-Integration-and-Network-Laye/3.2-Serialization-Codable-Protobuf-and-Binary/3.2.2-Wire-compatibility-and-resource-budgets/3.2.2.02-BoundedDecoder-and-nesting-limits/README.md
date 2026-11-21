# 3.2.2.02 BoundedDecoder and nesting limits [design]

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
guard data.count <= maximumBytes else { throw WireError.oversized }
```

**Core definition:** A bounded decoder validates transport size first and then validates collection/string budgets in the decoded model.

**Parameters return values and failures:** Post-decode checks do not prevent all parser allocations or deep-recursion costs. Use a tokenizer/streaming decoder for hostile unconstrained JSON.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

