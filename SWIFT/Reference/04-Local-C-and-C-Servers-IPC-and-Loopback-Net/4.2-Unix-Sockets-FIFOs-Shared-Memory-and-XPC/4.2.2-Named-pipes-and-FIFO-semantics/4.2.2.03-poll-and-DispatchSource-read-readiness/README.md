# 4.2.2.03 poll and DispatchSource read readiness

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int poll(struct pollfd*, nfds_t, int); DispatchSource.makeReadSource(fileDescriptor:queue:)
```

**Core definition:** Read readiness indicates an attempted read can make progress or observe terminal state.

**Parameters return values and failures:** Drain a bounded batch to EAGAIN, parse incrementally and serialize descriptor closure with callback retirement.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

