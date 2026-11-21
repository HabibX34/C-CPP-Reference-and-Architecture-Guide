# 3.2.4.04 BinaryGoldenTests and cross language fixtures [design]

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
Data([1, 2, 0, 0, 0, 2, 0, 0, 0, 9, 79, 75])
```

**Core definition:** The golden frame fixes version, kind, length, sequence and payload bytes identically across Swift/C++.

**Parameters return values and failures:** Test every split point and truncated EOF. A native struct memcpy is not an equivalent encoder.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

