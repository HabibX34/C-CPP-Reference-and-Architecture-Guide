# 4.2.2.05 FIFOTransport and owned path removal [design]

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
mkdtemp(directory); mkfifo(path, 0600); unlink(path)
```

**Core definition:** The FIFO fixture owns a private directory and records which resources it created before cleanup.

**Parameters return values and failures:** Never unlink a path merely because its name matches a convention. Clean up only successfully created resources.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

