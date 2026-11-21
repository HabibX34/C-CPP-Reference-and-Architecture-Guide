# 3.3 WebSockets SSE and gRPC Streaming

[Parent index](../README.md)

A transport stream supplies chunks chosen by buffering and scheduling, not message boundaries. The application needs a stateful parser with bounded retained state. WebSocket frames, SSE events and gRPC messages each impose a different framing and lifecycle contract; do not feed arbitrary network chunks directly into JSONDecoder and hope each chunk is one object.

WebSockets require an HTTP upgrade and frame processing including masking direction, control-frame limits, close handshake and fragmentation. URLSessionWebSocketTask implements the protocol; the app still owns a receive loop, one outbound serialization policy, heartbeat deadlines and cancellation. Ping success does not prove a later application request will succeed.

The supplied SSE decoder handles BOM, CR, LF, CRLF across chunks, comments, multiline data, event names, persistent IDs and bounded retry fields. It decodes UTF-8 only after a whole line is available, so split multibyte sequences remain intact. EOF without the terminating blank line discards an incomplete event. Reconnect state is separate from parser state: resume only when server event IDs actually support replay and deduplicate according to the application's delivery semantics.

gRPC Swift 2 layers generated service methods and protobuf messages over an HTTP/2 transport. Connection management is a structured lifetime owned by withGRPCClient or equivalent run/close orchestration. Deadlines and cancellation must reach RPC calls and stream producers. Bounded AsyncStream storage alone cannot slow a native producer; demand, rejection or a documented loss policy is required. NWPathMonitor reports path changes and cannot certify endpoint reachability or justify an infinite reconnect loop.

**Verification:** Run Framing.swift and the native protocol fixture. Test WebSocket ping/close and oversized frames separately. For package-based gRPC, build the pinned package and run the provided unary/streaming service fixture on a supported host.

- [3.3.1 WebSocket task lifecycle](3.3.1-WebSocket-task-lifecycle/README.md)
- [3.3.2 Server sent event framing](3.3.2-Server-sent-event-framing/README.md)
- [3.3.3 gRPC Swift transport and generated clients](3.3.3-gRPC-Swift-transport-and-generated-clients/README.md)
- [3.3.4 Application stream ownership](3.3.4-Application-stream-ownership/README.md)
