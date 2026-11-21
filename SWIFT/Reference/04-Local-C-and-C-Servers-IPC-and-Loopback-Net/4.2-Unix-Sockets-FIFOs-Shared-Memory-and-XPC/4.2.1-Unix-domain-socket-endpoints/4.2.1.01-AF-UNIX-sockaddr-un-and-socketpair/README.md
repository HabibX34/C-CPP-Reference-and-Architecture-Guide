# 4.2.1.01 AF_UNIX sockaddr_un and socketpair

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int socketpair(int, int, int, int[2]); struct sockaddr_un
```

**Core definition:** AF_UNIX supports local stream endpoints; socketpair creates a connected unnamed pair with two independently owned descriptors.

**Parameters return values and failures:** Close both endpoints and set inheritance policy. Pathname sockets additionally require owned path cleanup.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

