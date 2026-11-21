# 4.5.3.04 FrameDropPolicy and newest state semantics [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
enum OverflowPolicy { case newestState, rejectLossless }
```

**Core definition:** Different stream semantics require different overflow outcomes rather than a universal drop-oldest rule.

**Parameters return values and failures:** Expose dropped/coalesced counts. Lossless operations must receive a failure or wait for demand.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

