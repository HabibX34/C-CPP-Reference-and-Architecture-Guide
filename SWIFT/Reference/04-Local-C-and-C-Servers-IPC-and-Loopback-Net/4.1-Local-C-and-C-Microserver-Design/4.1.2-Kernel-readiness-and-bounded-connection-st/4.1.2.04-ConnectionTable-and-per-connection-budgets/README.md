# 4.1.2.04 ConnectionTable and per connection budgets [design]

[Parent index](../README.md)

**Module / library:** C++20; sys/socket.h, fcntl.h, sys/event.h or sys/epoll.h; Swift Network

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
std::map<int, Connection> connections
```

**Core definition:** The event-loop-owned table centralizes descriptor, parser and output-buffer lifetime with explicit admission and byte budgets.

**Parameters return values and failures:** Limit clients and each retained buffer before appending. Timeout checks must cover incomplete headers as well as idle established streams.

**Complete implementation files**

- [04-Native/server.cpp](../../../../../Examples/04-Native/server.cpp)
- [04-Native/NetworkConnection.swift](../../../../../Examples/04-Native/NetworkConnection.swift)

**Verification:** Build server.cpp with warnings enabled. The supplied Python harness validates unauthorized/authorized HTTP, duplicate headers, RFC handshake bytes, masking, ping/pong, fragmented UTF-8 and binary echo, close behavior and bounded malformed input.

**Primary sources:** [S10](../../../../../Sources.md#s10) [S13](../../../../../Sources.md#s13) [S14](../../../../../Sources.md#s14) [S48](../../../../../Sources.md#s48) [S49](../../../../../Sources.md#s49) [S50](../../../../../Sources.md#s50)

