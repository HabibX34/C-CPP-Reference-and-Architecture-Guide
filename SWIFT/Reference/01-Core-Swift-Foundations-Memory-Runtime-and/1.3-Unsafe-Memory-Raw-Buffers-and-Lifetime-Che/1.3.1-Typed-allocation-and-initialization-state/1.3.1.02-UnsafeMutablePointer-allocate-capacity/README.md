# 1.3.1.02 UnsafeMutablePointer.allocate(capacity:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
static func allocate(capacity: Int) -> UnsafeMutablePointer<Pointee>
```

**Core definition:** Typed allocation reserves correctly aligned but uninitialized storage for capacity elements.

**Parameters return values and failures:** Capacity must be nonnegative and budgeted. Deallocate through the corresponding pointer API after destroying live elements.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

