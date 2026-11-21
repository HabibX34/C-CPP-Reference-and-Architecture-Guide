# 5.3.4.04 Address Sanitizer and Thread Sanitizer boundary checks

[Parent index](../README.md)

**Module / library:** CNative, NativeBridge, Foundation, Dispatch; C++20 worker (-pthread)

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
-fsanitize=address; -fsanitize=thread; swift test --sanitize=thread
```

**Core definition:** Sanitizers instrument exercised memory/lifetime or synchronization paths across supported native/Swift builds.

**Parameters return values and failures:** Run ASan and TSan separately and preserve symbolized native frames. Unsupported host runtime failures must be reported rather than counted as passes.

**Complete implementation files**

- [05-Interop/NativePackage/Sources/NativeBridge/NativeBridge.swift](../../../../../Examples/05-Interop/NativePackage/Sources/NativeBridge/NativeBridge.swift)
- [05-Interop/NativePackage/Sources/NativeBridgeDemo/Demo.swift](../../../../../Examples/05-Interop/NativePackage/Sources/NativeBridgeDemo/Demo.swift)
- [05-Interop/worker_smoke.cpp](../../../../../Examples/05-Interop/worker_smoke.cpp)

**Verification:** The C++ harness starts zero-count and active workers, cancels and joins them, then proves callback counts stop changing after destroy. The Swift demo closes the subscription explicitly on success and failure before releasing its engine.

**Primary sources:** [S02](../../../../../Sources.md#s02) [S18](../../../../../Sources.md#s18) [S61](../../../../../Sources.md#s61) [S62](../../../../../Sources.md#s62)

