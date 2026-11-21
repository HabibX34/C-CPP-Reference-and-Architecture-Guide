# 3.2 Serialization Codable Protobuf and Binary Payloads

[Parent index](../README.md)

Codable is a protocol for translating between values and an encoder/decoder's data model. JSONDecoder allocates and validates Foundation/Swift representations; it is not a zero-allocation view into the network buffer. Enforce a transport byte budget first, then schema-level limits on collection counts, string lengths, recursion and numeric ranges. Large untrusted nested documents can need a streaming/tokenizing parser rather than a post-decode check.

Version the envelope and explicitly choose how to handle unknown fields, unknown enum values and absent versus null values. JSON number precision differs across language stacks; UInt64 identifiers can exceed another peer's exact integer range. Use a documented string representation where interoperability demands it. Dates need an agreed epoch or canonical text format and precision; Date's in-memory representation is not the schema.

Protocol Buffers uses field numbers, wire types and length-delimited submessages. Generated code handles parsing and preserves unknown fields according to the library contract, but semantic budgets and authorization remain application responsibilities. Never reuse a deleted field number; reserve it. oneof represents a mutually exclusive choice and must be evolved with awareness of older readers.

The binary reference frame is explicitly ten header bytes: version byte, kind byte, four-byte unsigned big-endian payload length, and four-byte unsigned big-endian sequence. Payload bytes follow. Decode with checked offsets and byte assembly, reject oversize lengths before allocation, and fail EOF with a partial header/payload. Native MemoryLayout, struct padding, C++ vtables and Swift reference bits never appear on the wire.

**Verification:** Round-trip Codable fixtures, reject wrong envelope versions and invalid finite values, then run Framing.swift at every two-chunk split including UTF-8 and CRLF boundaries. Compare native and Swift golden binary bytes.

- [3.2.1 Codable construction and schema errors](3.2.1-Codable-construction-and-schema-errors/README.md)
- [3.2.2 Wire compatibility and resource budgets](3.2.2-Wire-compatibility-and-resource-budgets/README.md)
- [3.2.3 Protocol Buffers and generated messages](3.2.3-Protocol-Buffers-and-generated-messages/README.md)
- [3.2.4 Binary encoding without layout assumptions](3.2.4-Binary-encoding-without-layout-assumptions/README.md)
