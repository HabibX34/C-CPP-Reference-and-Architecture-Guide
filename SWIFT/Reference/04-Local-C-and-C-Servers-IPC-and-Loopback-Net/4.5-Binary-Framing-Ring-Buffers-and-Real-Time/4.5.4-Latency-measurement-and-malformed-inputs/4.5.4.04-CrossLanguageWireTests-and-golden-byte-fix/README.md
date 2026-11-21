# 4.5.4.04 CrossLanguageWireTests and golden byte fixtures [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
Data([1,2,0,0,0,2,0,0,0,9,79,75])
```

**Core definition:** One golden vector is encoded/decoded identically by the Swift and native test paths.

**Parameters return values and failures:** Use fixed-width field values and compare every byte. Native struct layout is deliberately excluded.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

