# 4.1.1.01 socket bind listen and getsockname

[Parent index](../README.md)

**Module / library:** C++20; sys/socket.h, fcntl.h, sys/event.h or sys/epoll.h; Swift Network

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int socket(int, int, int); int bind(int, const struct sockaddr*, socklen_t); int listen(int, int); int getsockname(int, struct sockaddr*, socklen_t*)
```

**Core definition:** The kernel creates a socket object, binds a local endpoint and queues connection attempts after listen.

**Parameters return values and failures:** Each call returns -1 with errno on failure; own the descriptor immediately. Port zero lets the kernel choose an available ephemeral port.

**Complete implementation files**

- [04-Native/server.cpp](../../../../../Examples/04-Native/server.cpp)
- [04-Native/NetworkConnection.swift](../../../../../Examples/04-Native/NetworkConnection.swift)

**Verification:** Build server.cpp with warnings enabled. The supplied Python harness validates unauthorized/authorized HTTP, duplicate headers, RFC handshake bytes, masking, ping/pong, fragmented UTF-8 and binary echo, close behavior and bounded malformed input.

**Primary sources:** [S10](../../../../../Sources.md#s10) [S13](../../../../../Sources.md#s13) [S14](../../../../../Sources.md#s14) [S48](../../../../../Sources.md#s48) [S49](../../../../../Sources.md#s49) [S50](../../../../../Sources.md#s50)

