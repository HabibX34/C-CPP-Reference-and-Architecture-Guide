# 4.5.4.05 ShutdownDrainTests and incomplete final frames [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func finish() throws
```

**Core definition:** EOF is successful only when no incomplete header/payload remains in the decoder.

**Parameters return values and failures:** Reject truncated final frames; distinguish a clean empty stream from an abandoned partial message.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

