# 3.3.2.05 SSEFramingTests with every byte split [design]

[Parent index](../README.md)

**Module / library:** Foundation, Network; GRPCCore, GRPCNIOTransportHTTP2, GRPCProtobuf

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
for split in 0...fixture.count
```

**Core definition:** The fixture supplies every two-chunk split, including inside Arabic/emoji bytes and CRLF separators.

**Parameters return values and failures:** Assert the exact event list and persistent ID. Also test byte-at-a-time input and EOF without a blank line.

**Complete implementation files**

- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)
- [03-Network/WebSocket.swift](../../../../../Examples/03-Network/WebSocket.swift)
- [03-Network/GRPC/Package.swift](../../../../../Examples/03-Network/GRPC/Package.swift)
- [03-Network/GRPC/Sources/MeterDemo/Protos/meter.proto](../../../../../Examples/03-Network/GRPC/Sources/MeterDemo/Protos/meter.proto)
- [03-Network/GRPC/Sources/MeterDemo/Protos/grpc-swift-proto-generator-config.json](../../../../../Examples/03-Network/GRPC/Sources/MeterDemo/Protos/grpc-swift-proto-generator-config.json)
- [03-Network/GRPC/Sources/MeterDemo/Demo.swift](../../../../../Examples/03-Network/GRPC/Sources/MeterDemo/Demo.swift)

**Verification:** Run Framing.swift and the native protocol fixture. Test WebSocket ping/close and oversized frames separately. For package-based gRPC, build the pinned package and run the provided unary/streaming service fixture on a supported host.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S14](../../../../../Sources.md#s14) [S15](../../../../../Sources.md#s15) [S17](../../../../../Sources.md#s17) [S44](../../../../../Sources.md#s44)

