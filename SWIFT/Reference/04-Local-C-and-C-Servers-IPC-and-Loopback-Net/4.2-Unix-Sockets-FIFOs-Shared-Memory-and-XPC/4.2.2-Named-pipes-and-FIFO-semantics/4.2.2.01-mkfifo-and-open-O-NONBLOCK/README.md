# 4.2.2.01 mkfifo and open O_NONBLOCK

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int mkfifo(const char*, mode_t); int open(const char*, int, ...)
```

**Core definition:** A named FIFO is a filesystem object whose open/read/write behavior depends on peer presence and O_NONBLOCK.

**Parameters return values and failures:** Use O_EXCL-style ownership checks for creation workflows and handle ENXIO/EAGAIN without blocking the UI.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

