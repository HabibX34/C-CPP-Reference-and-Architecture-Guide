# 4.5.2.05 RingModelTests and overflow boundaries [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
SPSCRing<257>; 200000 ordered transfers
```

**Core definition:** A non-power-of-two capacity exercises general wraparound and validates FIFO order under concurrent load.

**Parameters return values and failures:** Check full/empty transitions and terminal emptiness. Run TSan separately and avoid compiling semantic assertions out of the fixture.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

