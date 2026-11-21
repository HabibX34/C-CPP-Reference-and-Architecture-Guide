# 4.2.1.02 Darwin sun_len and pathname limits

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
address.sun_len = length; address.sun_path
```

**Core definition:** Darwin sockaddr_un includes an address length and a bounded byte pathname array.

**Parameters return values and failures:** Check UTF-8 byte length including termination against sizeof(sun_path). Linux abstract sockets are a distinct Linux-only namespace.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

