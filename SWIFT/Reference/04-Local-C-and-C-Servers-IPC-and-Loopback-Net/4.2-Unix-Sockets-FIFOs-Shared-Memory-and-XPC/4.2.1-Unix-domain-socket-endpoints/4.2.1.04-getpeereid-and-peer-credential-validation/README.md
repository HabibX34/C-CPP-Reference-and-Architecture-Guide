# 4.2.1.04 getpeereid and peer credential validation [Darwin]

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** Darwin

**Declaration / syntax / ABI surface**

```text
int getpeereid(int, uid_t*, gid_t*)
```

**Core definition:** Darwin peer credentials let a connected local endpoint identify the peer's effective UID/GID.

**Parameters return values and failures:** Verify expected identity before accepting privileged operations. UID agreement alone may not meet a signed-service identity requirement.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

