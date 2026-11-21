# 4.2.3.04 SharedMemoryHeader and cross process layout [design]

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
magic[4]; version:u8; payloadCount:u32be
```

**Core definition:** The mapping header uses fixed wire fields rather than a compiler-native struct containing pointers or atomics.

**Parameters return values and failures:** Validate magic, version, extent and byte order before reading payload. Reject unsupported layouts instead of casting blindly.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

