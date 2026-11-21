# 4.5.2.02 SPSCRing and acquire release publication [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
writeIndex.store(next, std::memory_order_release); writeIndex.load(std::memory_order_acquire)
```

**Core definition:** The SPSC producer publishes initialized slots with release and the consumer acquires publication before reading.

**Parameters return values and failures:** Exactly one producer and one consumer are required. The reverse index edge protects a slot from premature reuse.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

