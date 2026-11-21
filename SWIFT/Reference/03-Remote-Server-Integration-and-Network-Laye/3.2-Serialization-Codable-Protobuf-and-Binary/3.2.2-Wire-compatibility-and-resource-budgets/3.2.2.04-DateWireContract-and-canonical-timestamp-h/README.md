# 3.2.2.04 DateWireContract and canonical timestamp handling [design]

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
ISO8601DateFormatter; Date(timeIntervalSince1970:)
```

**Core definition:** The schema chooses a timestamp representation, timezone and fractional precision rather than serializing Date memory.

**Parameters return values and failures:** Reject out-of-range dates and distinguish UTC instants from local calendar values.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

