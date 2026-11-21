# 4.5.1.03 FrameDecoder and partial prefix state [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
mutating func push(_ chunk: Data) throws -> [BinaryFrame]
```

**Core definition:** FrameDecoder retains incomplete header/payload state and emits only complete owned frames.

**Parameters return values and failures:** It caps retained input and fails partial EOF. Large transport chunks may need slicing into decoder-sized admissions.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

