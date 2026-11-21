# 4.1.2.01 kqueue and kevent [Darwin]

[Parent index](../README.md)

**Module / library:** C++20; sys/socket.h, fcntl.h, sys/event.h or sys/epoll.h; Swift Network

**Availability:** Darwin

**Declaration / syntax / ABI surface**

```text
int kqueue(void); int kevent(int, const struct kevent*, int, struct kevent*, int, const struct timespec*)
```

**Core definition:** Darwin kqueue reports readiness through registered read/write filters and event flags.

**Parameters return values and failures:** Check EV_ERROR and EOF, preserve partial buffers, and enable writable interest only for pending output.

**Complete implementation files**

- [04-Native/server.cpp](../../../../../Examples/04-Native/server.cpp)
- [04-Native/NetworkConnection.swift](../../../../../Examples/04-Native/NetworkConnection.swift)

**Verification:** Build server.cpp with warnings enabled. The supplied Python harness validates unauthorized/authorized HTTP, duplicate headers, RFC handshake bytes, masking, ping/pong, fragmented UTF-8 and binary echo, close behavior and bounded malformed input.

**Primary sources:** [S10](../../../../../Sources.md#s10) [S13](../../../../../Sources.md#s13) [S14](../../../../../Sources.md#s14) [S48](../../../../../Sources.md#s48) [S49](../../../../../Sources.md#s49) [S50](../../../../../Sources.md#s50)

