# 4.5.2.01 ByteRingBuffer and wraparound segments [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
head; tail; capacity; two wraparound segments
```

**Core definition:** A byte ring separates logical order from physical contiguous regions and must preserve occupancy bounds.

**Parameters return values and failures:** Borrowed segments expire before overwrite/reallocation. Reserve one slot or track count to distinguish full from empty.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

