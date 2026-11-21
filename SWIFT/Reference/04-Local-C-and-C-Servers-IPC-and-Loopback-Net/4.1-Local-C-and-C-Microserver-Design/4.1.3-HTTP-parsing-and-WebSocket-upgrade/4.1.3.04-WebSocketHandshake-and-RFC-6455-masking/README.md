# 4.1.3.04 WebSocketHandshake and RFC 6455 masking [design]

[Parent index](../README.md)

**Module / library:** C++20; sys/socket.h, fcntl.h, sys/event.h or sys/epoll.h; Swift Network

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
std::string websocketAccept(const std::string& key)
```

**Core definition:** The RFC handshake hashes the base64 key text plus the specified GUID with SHA-1 and base64-encodes the digest.

**Parameters return values and failures:** Validate a canonical 16-byte nonce key and version 13. SHA-1 here is protocol compatibility, not the authentication primitive.

**Complete implementation files**

- [04-Native/server.cpp](../../../../../Examples/04-Native/server.cpp)
- [04-Native/NetworkConnection.swift](../../../../../Examples/04-Native/NetworkConnection.swift)

**Verification:** Build server.cpp with warnings enabled. The supplied Python harness validates unauthorized/authorized HTTP, duplicate headers, RFC handshake bytes, masking, ping/pong, fragmented UTF-8 and binary echo, close behavior and bounded malformed input.

**Primary sources:** [S10](../../../../../Sources.md#s10) [S13](../../../../../Sources.md#s13) [S14](../../../../../Sources.md#s14) [S48](../../../../../Sources.md#s48) [S49](../../../../../Sources.md#s49) [S50](../../../../../Sources.md#s50)

