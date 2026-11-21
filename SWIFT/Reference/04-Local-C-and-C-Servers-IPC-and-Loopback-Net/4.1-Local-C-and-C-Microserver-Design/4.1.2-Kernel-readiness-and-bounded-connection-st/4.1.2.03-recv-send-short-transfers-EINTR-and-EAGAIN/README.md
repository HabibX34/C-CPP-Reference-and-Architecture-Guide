# 4.1.2.03 recv send short transfers EINTR and EAGAIN

[Parent index](../README.md)

**Module / library:** C++20; sys/socket.h, fcntl.h, sys/event.h or sys/epoll.h; Swift Network

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
ssize_t recv(int, void*, size_t, int); ssize_t send(int, const void*, size_t, int)
```

**Core definition:** Socket I/O transfers a prefix of available bytes, can be interrupted and can report would-block independently of message framing.

**Parameters return values and failures:** Zero recv is EOF. Advance send offset only by a positive return and retain the remaining bytes for writable readiness.

**Complete implementation files**

- [04-Native/server.cpp](../../../../../Examples/04-Native/server.cpp)
- [04-Native/NetworkConnection.swift](../../../../../Examples/04-Native/NetworkConnection.swift)

**Verification:** Build server.cpp with warnings enabled. The supplied Python harness validates unauthorized/authorized HTTP, duplicate headers, RFC handshake bytes, masking, ping/pong, fragmented UTF-8 and binary echo, close behavior and bounded malformed input.

**Primary sources:** [S10](../../../../../Sources.md#s10) [S13](../../../../../Sources.md#s13) [S14](../../../../../Sources.md#s14) [S48](../../../../../Sources.md#s48) [S49](../../../../../Sources.md#s49) [S50](../../../../../Sources.md#s50)

