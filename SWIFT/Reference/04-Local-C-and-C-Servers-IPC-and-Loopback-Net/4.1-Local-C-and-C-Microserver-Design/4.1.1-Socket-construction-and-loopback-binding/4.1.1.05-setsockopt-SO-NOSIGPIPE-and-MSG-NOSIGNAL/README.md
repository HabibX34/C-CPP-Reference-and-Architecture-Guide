# 4.1.1.05 setsockopt SO_NOSIGPIPE and MSG_NOSIGNAL [Platform gated]

[Parent index](../README.md)

**Module / library:** C++20; sys/socket.h, fcntl.h, sys/event.h or sys/epoll.h; Swift Network

**Availability:** Platform gated

**Declaration / syntax / ABI surface**

```text
setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof(one)); send(fd, data, size, MSG_NOSIGNAL)
```

**Core definition:** Darwin socket options and Linux send flags suppress SIGPIPE for socket writes using different APIs.

**Parameters return values and failures:** Compile by platform. Handle EPIPE as an ordinary connection failure; pipe writes need a separate process-wide signal policy.

**Complete implementation files**

- [04-Native/server.cpp](../../../../../Examples/04-Native/server.cpp)
- [04-Native/NetworkConnection.swift](../../../../../Examples/04-Native/NetworkConnection.swift)

**Verification:** Build server.cpp with warnings enabled. The supplied Python harness validates unauthorized/authorized HTTP, duplicate headers, RFC handshake bytes, masking, ping/pong, fragmented UTF-8 and binary echo, close behavior and bounded malformed input.

**Primary sources:** [S10](../../../../../Sources.md#s10) [S13](../../../../../Sources.md#s13) [S14](../../../../../Sources.md#s14) [S48](../../../../../Sources.md#s48) [S49](../../../../../Sources.md#s49) [S50](../../../../../Sources.md#s50)

