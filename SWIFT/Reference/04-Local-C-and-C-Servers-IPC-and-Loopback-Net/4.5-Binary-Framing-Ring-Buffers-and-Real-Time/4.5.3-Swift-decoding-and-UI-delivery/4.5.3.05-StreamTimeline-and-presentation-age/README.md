# 4.5.3.05 StreamTimeline and presentation age [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
producedAt; decodedAt; presentedAt
```

**Core definition:** A stream timeline distinguishes acquisition, parse and presentation latency within a defined monotonic clock domain.

**Parameters return values and failures:** Cross-process clocks need a stated relationship. Wall-clock timestamps alone do not measure stable elapsed latency.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

