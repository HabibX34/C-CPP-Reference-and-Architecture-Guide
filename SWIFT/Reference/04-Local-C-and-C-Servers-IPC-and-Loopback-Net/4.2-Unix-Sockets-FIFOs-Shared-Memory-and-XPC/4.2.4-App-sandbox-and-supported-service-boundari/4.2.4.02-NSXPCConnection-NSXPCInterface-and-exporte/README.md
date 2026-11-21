# 4.2.4.02 NSXPCConnection NSXPCInterface and exported objects [macOS service design]

[Parent index](../README.md)

**Module / library:** C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS

**Availability:** macOS service design

**Declaration / syntax / ABI surface**

```text
NSXPCConnection(serviceName:); NSXPCInterface(with:)
```

**Core definition:** An XPC connection marshals an Objective-C-compatible protocol across a supported macOS service boundary.

**Parameters return values and failures:** Configure exported/remote interfaces and validate input classes. Keep service identity and signing requirements in the deployment contract.

**Complete implementation files**

- [04-Native/ipc.c](../../../../../Examples/04-Native/ipc.c)

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

**Primary sources:** [S48](../../../../../Sources.md#s48) [S51](../../../../../Sources.md#s51) [S52](../../../../../Sources.md#s52) [S53](../../../../../Sources.md#s53)

