# 4.2.3.01 shm_open ftruncate and descriptor ownership

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int shm_open(const char*, int, mode_t); int ftruncate(int, off_t)
```

**Core definition:** A shared-memory namespace entry yields a descriptor; truncation establishes mapped extent before access.

**Parameters return values and failures:** Use O_CREAT|O_EXCL for new ownership, validate size conversions and reject an unexpected preexisting object.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

