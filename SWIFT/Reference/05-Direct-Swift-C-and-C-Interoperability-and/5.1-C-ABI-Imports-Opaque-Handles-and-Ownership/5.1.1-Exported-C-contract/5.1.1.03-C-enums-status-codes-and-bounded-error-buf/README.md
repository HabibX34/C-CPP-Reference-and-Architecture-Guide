# 5.1.1.03 C enums status codes and bounded error buffers

[Parent index](../README.md)

**Module / library:** guide.h / CNative Clang module; C++ implementation; Foundation wrapper

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
typedef struct guide_error { int32_t code; char message[128]; } guide_error
```

**Core definition:** A fixed bounded error output avoids dangling exception/string pointers at the boundary.

**Parameters return values and failures:** The callee terminates its text and returns a status; Swift copies the message while valid. Never throw across the C ABI.

**Complete implementation files**

- [05-Interop/NativePackage/Native/include/guide.h](../../../../../Examples/05-Interop/NativePackage/Native/include/guide.h)
- [05-Interop/NativePackage/Native/guide.cpp](../../../../../Examples/05-Interop/NativePackage/Native/guide.cpp)
- [05-Interop/NativePackage/Native/include/module.modulemap](../../../../../Examples/05-Interop/NativePackage/Native/include/module.modulemap)
- [05-Interop/native_smoke.c](../../../../../Examples/05-Interop/native_smoke.c)

**Verification:** Compile the public header as C17 and the implementation as C++20. The native harness checks ABI negotiation, sum errors, copied-byte release, immediate completion and worker teardown. Run the Swift package on a Swift 6 host and verify closed-handle rejection.

**Primary sources:** [S18](../../../../../Sources.md#s18) [S20](../../../../../Sources.md#s20) [S59](../../../../../Sources.md#s59) [S60](../../../../../Sources.md#s60)

