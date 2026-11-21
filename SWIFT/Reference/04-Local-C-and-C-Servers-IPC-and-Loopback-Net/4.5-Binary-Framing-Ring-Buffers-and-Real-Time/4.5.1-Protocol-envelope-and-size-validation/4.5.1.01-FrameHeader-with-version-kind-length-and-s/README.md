# 4.5.1.01 FrameHeader with version kind length and sequence [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
version:u8 kind:u8 length:u32be sequence:u32be
```

**Core definition:** The ten-byte header fixes byte-level compatibility independently of compiler alignment.

**Parameters return values and failures:** Reject unknown versions/kinds as policy requires. Define sequence wraparound and session generation before using it for ordering.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

