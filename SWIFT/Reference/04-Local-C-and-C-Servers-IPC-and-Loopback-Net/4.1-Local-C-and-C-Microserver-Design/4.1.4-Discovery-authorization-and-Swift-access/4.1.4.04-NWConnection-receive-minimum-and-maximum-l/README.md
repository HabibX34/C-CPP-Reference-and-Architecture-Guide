# 4.1.4.04 NWConnection.receive minimum and maximum lengths

[Parent index](../README.md)

**Module / library:** C++20; sys/socket.h, fcntl.h, sys/event.h or sys/epoll.h; Swift Network

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
connection.receive(minimumIncompleteLength: 1, maximumLength: 65536) { data, context, complete, error in }
```

**Core definition:** The callback delivers a chunk and completion/error state; issue another receive according to demand.

**Parameters return values and failures:** Feed an incremental decoder, not one-message-per-callback logic. Stop receiving after terminal cancellation or EOF.

**Complete implementation files**

- [04-Native/server.cpp](../../../../../Examples/04-Native/server.cpp)
- [04-Native/NetworkConnection.swift](../../../../../Examples/04-Native/NetworkConnection.swift)

**Verification:** Build server.cpp with warnings enabled. The supplied Python harness validates unauthorized/authorized HTTP, duplicate headers, RFC handshake bytes, masking, ping/pong, fragmented UTF-8 and binary echo, close behavior and bounded malformed input.

**Primary sources:** [S10](../../../../../Sources.md#s10) [S13](../../../../../Sources.md#s13) [S14](../../../../../Sources.md#s14) [S48](../../../../../Sources.md#s48) [S49](../../../../../Sources.md#s49) [S50](../../../../../Sources.md#s50)

