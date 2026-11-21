# 4.2.1.05 UnixSocketTransport and app group placement [design]

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
FileManager.default.containerURL(forSecurityApplicationGroupIdentifier:)
```

**Core definition:** A Unix endpoint in an app-group container uses an entitled shared location rather than guessed sandbox paths.

**Parameters return values and failures:** Both participants need matching capability and permissions. Cleanup must verify ownership and avoid unlinking another live instance's socket.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

