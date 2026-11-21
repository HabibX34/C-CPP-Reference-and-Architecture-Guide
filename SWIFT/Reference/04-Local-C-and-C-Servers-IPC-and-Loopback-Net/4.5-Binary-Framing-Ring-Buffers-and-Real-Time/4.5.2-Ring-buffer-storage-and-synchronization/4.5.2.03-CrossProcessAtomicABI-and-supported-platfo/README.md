# 4.5.2.03 CrossProcessAtomicABI and supported platform assumptions [design]

[Parent index](../README.md)

**Module / library:** C++20 <atomic> <thread> (-pthread); Swift Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
std::atomic<std::size_t>; mmap
```

**Core definition:** An in-process C++ atomic proof does not specify a portable cross-process Swift/C++ representation.

**Parameters return values and failures:** Record ABI, alignment, lock-freedom and supported process-shared semantics; otherwise use a documented shared synchronization primitive.

**Complete implementation files**

- [04-Native/ring.cpp](../../../../../Examples/04-Native/ring.cpp)
- [03-Network/Framing.swift](../../../../../Examples/03-Network/Framing.swift)

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

**Primary sources:** [S13](../../../../../Sources.md#s13) [S48](../../../../../Sources.md#s48) [S58](../../../../../Sources.md#s58)

