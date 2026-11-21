# 5.1.3.03 withCString and pointer plus count arguments

[Parent index](../README.md)

**Module / library:** guide.h / CNative Clang module; C++ implementation; Foundation wrapper

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
values.withUnsafeBufferPointer { guide_engine_sum(handle, $0.baseAddress, $0.count, &output, &error) }
```

**Core definition:** The native call borrows an array buffer synchronously; no pointer survives the closure.

**Parameters return values and failures:** Native code must not retain the pointer. For asynchronous consumption, copy or extend an explicit allocation owner's lifetime.

**Complete implementation files**

- [05-Interop/NativePackage/Native/include/guide.h](../../../../../Examples/05-Interop/NativePackage/Native/include/guide.h)
- [05-Interop/NativePackage/Native/guide.cpp](../../../../../Examples/05-Interop/NativePackage/Native/guide.cpp)
- [05-Interop/NativePackage/Native/include/module.modulemap](../../../../../Examples/05-Interop/NativePackage/Native/include/module.modulemap)
- [05-Interop/native_smoke.c](../../../../../Examples/05-Interop/native_smoke.c)

**Verification:** Compile the public header as C17 and the implementation as C++20. The native harness checks ABI negotiation, sum errors, copied-byte release, immediate completion and worker teardown. Run the Swift package on a Swift 6 host and verify closed-handle rejection.

**Primary sources:** [S18](../../../../../Sources.md#s18) [S20](../../../../../Sources.md#s20) [S59](../../../../../Sources.md#s59) [S60](../../../../../Sources.md#s60)

