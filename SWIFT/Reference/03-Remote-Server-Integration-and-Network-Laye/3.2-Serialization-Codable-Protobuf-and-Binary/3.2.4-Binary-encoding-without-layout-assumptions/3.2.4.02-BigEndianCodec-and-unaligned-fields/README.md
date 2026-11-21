# 3.2.4.02 BigEndianCodec and unaligned fields [design]

[Parent index](../README.md)

**Module / library:** Foundation Codable; optional SwiftProtobuf generated module

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
value = bytes.reduce(UInt32(0)) { ($0 << 8) | UInt32($1) }
```

**Core definition:** Big-endian assembly reads explicit wire bytes without alignment or native-layout assumptions.

**Parameters return values and failures:** Use fixed byte counts and widths. Native byteSwapped alone does not validate an input buffer.

**Complete implementation files**

- [03-Network/Serialization.swift](../../../../../Examples/03-Network/Serialization.swift)

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

**Primary sources:** [S41](../../../../../Sources.md#s41) [S42](../../../../../Sources.md#s42) [S43](../../../../../Sources.md#s43)

