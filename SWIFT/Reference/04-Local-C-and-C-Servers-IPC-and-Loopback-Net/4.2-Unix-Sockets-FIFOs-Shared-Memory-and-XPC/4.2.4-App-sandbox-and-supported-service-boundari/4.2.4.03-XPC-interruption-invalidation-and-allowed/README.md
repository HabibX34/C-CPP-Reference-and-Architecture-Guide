# 4.2.4.03 XPC interruption invalidation and allowed classes [macOS service design]

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** macOS service design

**Declaration / syntax / ABI surface**

```text
connection.interruptionHandler; connection.invalidationHandler; interface.setClasses(_:for:argumentIndex:ofReply:)
```

**Core definition:** Interruption can permit recovery; invalidation is terminal. Allowed classes constrain decoded object graphs.

**Parameters return values and failures:** Complete pending requests on terminal failure, avoid reconnect storms and invalidate the old generation's callbacks.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

