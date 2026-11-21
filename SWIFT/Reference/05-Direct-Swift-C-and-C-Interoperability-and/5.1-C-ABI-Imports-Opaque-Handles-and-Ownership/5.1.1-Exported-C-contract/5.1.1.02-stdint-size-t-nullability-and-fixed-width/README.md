# 5.1.1.02 stdint size_t nullability and fixed width ABI fields

[Parent index](../README.md)

**Module / library:** guide.h / CNative Clang module; C++ implementation; Foundation wrapper

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
uint32_t; int32_t; size_t; typedef struct guide_engine guide_engine
```

**Core definition:** Fixed-width fields define protocol/ABI values; size_t represents in-process extents; incomplete structs hide native layout.

**Parameters return values and failures:** Validate size conversions on each architecture. Pointer nullability and valid ranges remain caller/implementation preconditions.

**Complete implementation files**

- [05-Interop/NativePackage/Native/include/guide.h](../../../../../Examples/05-Interop/NativePackage/Native/include/guide.h)
- [05-Interop/NativePackage/Native/guide.cpp](../../../../../Examples/05-Interop/NativePackage/Native/guide.cpp)
- [05-Interop/NativePackage/Native/include/module.modulemap](../../../../../Examples/05-Interop/NativePackage/Native/include/module.modulemap)
- [05-Interop/native_smoke.c](../../../../../Examples/05-Interop/native_smoke.c)

**Verification:** Compile the public header as C17 and the implementation as C++20. The native harness checks ABI negotiation, sum errors, copied-byte release, immediate completion and worker teardown. Run the Swift package on a Swift 6 host and verify closed-handle rejection.

**Primary sources:** [S18](../../../../../Sources.md#s18) [S20](../../../../../Sources.md#s20) [S59](../../../../../Sources.md#s59) [S60](../../../../../Sources.md#s60)

