# 4.5.3.01 BorrowedFrame and retained storage lifetime [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct BorrowedFrame { let owner: Data; let range: Range<Int> }
```

**Core definition:** A borrowed frame must keep its storage owner alive and prevent mutation/overwrite during use.

**Parameters return values and failures:** For cross-actor transfer prefer owned immutable Data. Never capture a temporary raw-buffer pointer into a Task.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

