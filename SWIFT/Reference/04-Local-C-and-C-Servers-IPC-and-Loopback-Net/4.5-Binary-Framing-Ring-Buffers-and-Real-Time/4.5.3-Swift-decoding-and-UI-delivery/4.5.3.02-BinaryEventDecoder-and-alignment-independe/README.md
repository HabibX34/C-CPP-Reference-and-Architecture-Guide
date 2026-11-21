# 4.5.3.02 BinaryEventDecoder and alignment independent loads [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
UInt32(bigEndian: raw.loadUnaligned(as: UInt32.self))
```

**Core definition:** An alignment-independent integer load still needs byte extent, valid bitwise representation and endian conversion.

**Parameters return values and failures:** The reference byte-assembly decoder avoids native alignment entirely and rejects truncated prefixes.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

