# 4.1.2.02 epoll_create1 epoll_ctl and epoll_wait [Linux backend only]

[Parent index](../README.md)

**Module / library:** C++20; sys/socket.h, fcntl.h, sys/event.h or sys/epoll.h; Swift Network

**Availability:** Linux backend only

**Declaration / syntax / ABI surface**

```text
int epoll_create1(int); int epoll_ctl(int, int, int, struct epoll_event*); int epoll_wait(int, struct epoll_event*, int, int)
```

**Core definition:** Linux epoll maintains an interest set and returns level-triggered readiness in this implementation.

**Parameters return values and failures:** EPOLLIN is not one message. Copy packed event fields before forwarding through templates; handle EINTR and error/hangup flags.

**Complete implementation files**

- [04-Native/server.cpp](../../../../../Examples/04-Native/server.cpp)
- [04-Native/NetworkConnection.swift](../../../../../Examples/04-Native/NetworkConnection.swift)

**Verification:** Build server.cpp with warnings enabled. The supplied Python harness validates unauthorized/authorized HTTP, duplicate headers, RFC handshake bytes, masking, ping/pong, fragmented UTF-8 and binary echo, close behavior and bounded malformed input.

**Primary sources:** [S10](../../../../../Sources.md#s10) [S13](../../../../../Sources.md#s13) [S14](../../../../../Sources.md#s14) [S48](../../../../../Sources.md#s48) [S49](../../../../../Sources.md#s49) [S50](../../../../../Sources.md#s50)

