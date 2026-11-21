# 4.5.1.02 LengthPrefixCodec and maximum payload budget [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
guard length <= maximum else { throw WireError.oversized }
```

**Core definition:** LengthPrefixCodec validates the declared payload budget before reserving or waiting for storage.

**Parameters return values and failures:** Check integer conversion and header-plus-length arithmetic. Valid arithmetic is still subject to resource budgets.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

