# 4.2.2.04 SIGPIPE policy and broken peer handling

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
sigaction(SIGPIPE, &ignored, NULL)
```

**Core definition:** A process-wide ignored SIGPIPE policy lets broken pipe writes return EPIPE rather than terminate the process.

**Parameters return values and failures:** Establish policy once at startup. Temporarily toggling it around one write is unsafe in a multithreaded process.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

