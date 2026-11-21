# 1.3.3.05 withUnsafeTemporaryAllocation(of:capacity:_:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
withUnsafeTemporaryAllocation(of: UInt8.self, capacity: 16) { scratch in }
```

**Core definition:** A scoped temporary allocation provides uninitialized scratch storage and releases it after the closure; stack placement is not a contractual guarantee.

**Parameters return values and failures:** Initialize nontrivial elements before reading and destroy them before return. Never escape scratch pointers.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

