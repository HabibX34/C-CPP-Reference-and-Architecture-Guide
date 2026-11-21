# 5.1.4.03 @_cdecl compatibility surface and underscored API limits

[Parent index](../README.md)

**Module / library:** guide.h / CNative Clang module; C++ implementation; Foundation wrapper

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@_cdecl("symbol_name")
```

**Core definition:** The underscored attribute has historically exposed compatible Swift functions under C symbols but is not a stable general-purpose language contract.

**Parameters return values and failures:** Keep it isolated when maintaining older compatibility code. Prefer supported exports or a native C facade for new stable distribution boundaries.

**Complete implementation files**

- [05-Interop/NativePackage/Native/include/guide.h](../../../../../Examples/05-Interop/NativePackage/Native/include/guide.h)
- [05-Interop/NativePackage/Native/guide.cpp](../../../../../Examples/05-Interop/NativePackage/Native/guide.cpp)
- [05-Interop/NativePackage/Native/include/module.modulemap](../../../../../Examples/05-Interop/NativePackage/Native/include/module.modulemap)
- [05-Interop/native_smoke.c](../../../../../Examples/05-Interop/native_smoke.c)

**Verification:** Compile the public header as C17 and the implementation as C++20. The native harness checks ABI negotiation, sum errors, copied-byte release, immediate completion and worker teardown. Run the Swift package on a Swift 6 host and verify closed-handle rejection.

**Primary sources:** [S18](../../../../../Sources.md#s18) [S20](../../../../../Sources.md#s20) [S59](../../../../../Sources.md#s59) [S60](../../../../../Sources.md#s60)

