# 4.5.4.01 ContinuousClock and monotonic latency intervals

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
ContinuousClock.now; start.duration(to: end)
```

**Core definition:** Monotonic instants measure elapsed intervals without wall-clock adjustment artifacts.

**Parameters return values and failures:** Record clock domain and suspend behavior. Do not compare unrelated clock types as if they shared an epoch.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

