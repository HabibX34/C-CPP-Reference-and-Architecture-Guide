# 1.2.4.04 toOpaque() and fromOpaque(_:)

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func toOpaque() -> UnsafeMutableRawPointer; static func fromOpaque(_ value: UnsafeRawPointer) -> Unmanaged<Instance>
```

**Core definition:** Opaque conversion preserves an address, not runtime type proof or allocation ownership.

**Parameters return values and failures:** Reconstruct the original context type only. Reject nil in the C trampoline; never dereference a stale generation's pointer.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

