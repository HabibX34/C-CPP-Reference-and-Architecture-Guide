# 5.3.3.05 BoundedCallbackQueue and dropped event metrics [design]

[Parent index](../README.md)

**Module / library:** CNative, NativeBridge, Foundation, Dispatch; C++20 worker (-pthread)

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
case .dropped: finish(throwing: NativeError.overflow)
```

**Core definition:** The adapter makes overflow visible and requests stop through stream termination.

**Parameters return values and failures:** Telemetry may instead count/drop newest state, but lossless command/event contracts must never silently discard data.

**Complete implementation files**

- [05-Interop/NativePackage/Sources/NativeBridge/NativeBridge.swift](../../../../../Examples/05-Interop/NativePackage/Sources/NativeBridge/NativeBridge.swift)
- [05-Interop/NativePackage/Sources/NativeBridgeDemo/Demo.swift](../../../../../Examples/05-Interop/NativePackage/Sources/NativeBridgeDemo/Demo.swift)
- [05-Interop/worker_smoke.cpp](../../../../../Examples/05-Interop/worker_smoke.cpp)

**Verification:** The C++ harness starts zero-count and active workers, cancels and joins them, then proves callback counts stop changing after destroy. The Swift demo closes the subscription explicitly on success and failure before releasing its engine.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S18](../../../../../Sources.md#s18) [S61](../../../../../Sources.md#s61) [S62](../../../../../Sources.md#s62)

