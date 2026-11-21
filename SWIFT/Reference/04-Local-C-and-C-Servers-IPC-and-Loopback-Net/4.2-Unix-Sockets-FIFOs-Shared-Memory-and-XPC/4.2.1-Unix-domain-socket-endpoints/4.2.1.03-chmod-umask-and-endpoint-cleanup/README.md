# 4.2.1.03 chmod umask and endpoint cleanup

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int chmod(const char*, mode_t); mode_t umask(mode_t)
```

**Core definition:** Directory/endpoint permissions restrict path access while umask influences creation permissions process-wide.

**Parameters return values and failures:** Prefer a private 0700 directory. Do not temporarily change a process-wide umask concurrently without coordinated policy.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

