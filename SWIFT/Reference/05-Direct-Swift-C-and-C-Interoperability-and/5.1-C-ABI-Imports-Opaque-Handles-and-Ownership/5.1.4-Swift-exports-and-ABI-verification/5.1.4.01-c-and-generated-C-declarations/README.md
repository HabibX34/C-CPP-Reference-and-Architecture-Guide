# 5.1.4.01 @c and generated C declarations [Swift 6.4+]

[Parent index](../README.md)

**Module / library:** guide.h / CNative Clang module; C++ implementation; Foundation wrapper

**Availability:** Swift 6.4+

**Declaration / syntax / ABI surface**

```text
@c
```

**Core definition:** Swift 6.4 supports explicitly described C exports as a version-gated language feature.

**Parameters return values and failures:** Use the release's documented allowed types and emitted declarations. Baseline examples keep the C entry point in native code.

**Complete implementation files**

- [05-Interop/NativePackage/Native/include/guide.h](../../../../../Examples/05-Interop/NativePackage/Native/include/guide.h)
- [05-Interop/NativePackage/Native/guide.cpp](../../../../../Examples/05-Interop/NativePackage/Native/guide.cpp)
- [05-Interop/NativePackage/Native/include/module.modulemap](../../../../../Examples/05-Interop/NativePackage/Native/include/module.modulemap)
- [05-Interop/native_smoke.c](../../../../../Examples/05-Interop/native_smoke.c)

**Verification:** Compile the public header as C17 and the implementation as C++20. The native harness checks ABI negotiation, sum errors, copied-byte release, immediate completion and worker teardown. Run the Swift package on a Swift 6 host and verify closed-handle rejection.

**Primary sources:** [S18](../../../../../Sources.md#s18) [S20](../../../../../Sources.md#s20) [S59](../../../../../Sources.md#s59) [S60](../../../../../Sources.md#s60)

