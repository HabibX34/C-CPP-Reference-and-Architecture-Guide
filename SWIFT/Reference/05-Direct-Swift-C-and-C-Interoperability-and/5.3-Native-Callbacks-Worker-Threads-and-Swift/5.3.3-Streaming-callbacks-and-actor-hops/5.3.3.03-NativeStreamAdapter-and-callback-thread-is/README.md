# 5.3.3.03 NativeStreamAdapter and callback thread isolation [design]

[Parent index](../README.md)

**Module / library:** CNative, NativeBridge, Foundation, Dispatch; C++20 worker (-pthread)

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
private func nativeCallback(_ raw: UnsafeMutableRawPointer?, _ value: UInt32, _ status: Int32)
```

**Core definition:** The trampoline extracts an owned scalar and forwards it through a Sendable continuation without directly touching UI state.

**Parameters return values and failures:** The box's immutable fields and continuation contract support concurrent callback delivery. Raw pointers never cross into a Task payload.

**Complete implementation files**

- [05-Interop/NativePackage/Sources/NativeBridge/NativeBridge.swift](../../../../../Examples/05-Interop/NativePackage/Sources/NativeBridge/NativeBridge.swift)
- [05-Interop/NativePackage/Sources/NativeBridgeDemo/Demo.swift](../../../../../Examples/05-Interop/NativePackage/Sources/NativeBridgeDemo/Demo.swift)
- [05-Interop/worker_smoke.cpp](../../../../../Examples/05-Interop/worker_smoke.cpp)

**Verification:** The C++ harness starts zero-count and active workers, cancels and joins them, then proves callback counts stop changing after destroy. The Swift demo closes the subscription explicitly on success and failure before releasing its engine.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S18](../../../../../Sources.md#s18) [S61](../../../../../Sources.md#s61) [S62](../../../../../Sources.md#s62)

