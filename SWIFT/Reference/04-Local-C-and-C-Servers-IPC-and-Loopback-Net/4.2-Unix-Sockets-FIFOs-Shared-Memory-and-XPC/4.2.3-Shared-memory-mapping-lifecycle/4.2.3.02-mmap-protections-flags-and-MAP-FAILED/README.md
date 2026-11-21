# 4.2.3.02 mmap protections flags and MAP_FAILED

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
void *mmap(void*, size_t, int, int, int, off_t)
```

**Core definition:** mmap maps pages with requested protections and MAP_SHARED visibility; success returns an address and failure returns MAP_FAILED.

**Parameters return values and failures:** Validate descriptor extent and offset alignment. MAP_SHARED is not a synchronization or durability protocol by itself.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

