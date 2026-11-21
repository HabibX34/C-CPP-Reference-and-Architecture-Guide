# 3.3.2.03 SSEDecoder with incremental UTF8 framing [design]

[Parent index](../README.md)

**Module / library:** Foundation, Network; GRPCCore, GRPCNIOTransportHTTP2, GRPCProtobuf

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
mutating func push(_ bytes: Data) throws -> [ServerEvent]
```

**Core definition:** SSEDecoder retains incomplete line bytes across calls and dispatches a data event only after its terminating blank line.

**Parameters return values and failures:** Handles BOM, CR/LF/CRLF, comments and multiline data. Oversize lines/events or invalid UTF-8 throw.

**Complete implementation files**

- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)
- [03-Network/WebSocket.swift](../../../../../Examples/03-Network/WebSocket.swift)
- [03-Network/GRPC/Package.swift](../../../../../Examples/03-Network/GRPC/Package.swift)
- [03-Network/GRPC/Sources/MeterDemo/Protos/meter.proto](../../../../../Examples/03-Network/GRPC/Sources/MeterDemo/Protos/meter.proto)
- [03-Network/GRPC/Sources/MeterDemo/Protos/grpc-swift-proto-generator-config.json](../../../../../Examples/03-Network/GRPC/Sources/MeterDemo/Protos/grpc-swift-proto-generator-config.json)
- [03-Network/GRPC/Sources/MeterDemo/Demo.swift](../../../../../Examples/03-Network/GRPC/Sources/MeterDemo/Demo.swift)

**Verification:** Run Framing.swift and the native protocol fixture. Test WebSocket ping/close and oversized frames separately. For package-based gRPC, build the pinned package and run the provided unary/streaming service fixture on a supported host.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S14](../../../../../Sources.md#s14) [S15](../../../../../Sources.md#s15) [S17](../../../../../Sources.md#s17) [S44](../../../../../Sources.md#s44)

