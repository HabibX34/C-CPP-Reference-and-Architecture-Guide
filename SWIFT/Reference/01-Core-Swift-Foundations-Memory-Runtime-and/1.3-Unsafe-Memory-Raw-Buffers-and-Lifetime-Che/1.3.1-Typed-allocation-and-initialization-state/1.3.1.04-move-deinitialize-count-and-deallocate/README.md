# 1.3.1.04 move() deinitialize(count:) and deallocate()

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func move() -> Pointee; func deinitialize(count: Int) -> UnsafeMutableRawPointer; func deallocate()
```

**Core definition:** move consumes one initialized slot; deinitialize ends element lifetimes; deallocate releases storage without implicitly destroying live values.

**Parameters return values and failures:** Track initialized count even when construction throws. Reading a moved or destroyed slot is invalid.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

