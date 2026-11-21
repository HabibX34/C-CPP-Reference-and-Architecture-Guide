# 4.5.1.05 ProtocolNegotiation and incompatible version errors [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
guard header[0] == 1 else { throw WireError.invalidHeader }
```

**Core definition:** Protocol negotiation rejects incompatible framing before interpreting later fields.

**Parameters return values and failures:** Document supported versions and an explicit upgrade/reconnect path. Do not guess a version from malformed payload bytes.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

