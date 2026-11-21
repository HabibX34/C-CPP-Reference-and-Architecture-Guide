# 4.2.3.03 munmap close and shm_unlink

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int munmap(void*, size_t); int close(int); int shm_unlink(const char*)
```

**Core definition:** Mapping lifetime, descriptor lifetime and name lifetime are independent and each needs cleanup.

**Parameters return values and failures:** Closing does not unmap; unlinking does not revoke existing mappings. Retire readers before unmapping their storage.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

