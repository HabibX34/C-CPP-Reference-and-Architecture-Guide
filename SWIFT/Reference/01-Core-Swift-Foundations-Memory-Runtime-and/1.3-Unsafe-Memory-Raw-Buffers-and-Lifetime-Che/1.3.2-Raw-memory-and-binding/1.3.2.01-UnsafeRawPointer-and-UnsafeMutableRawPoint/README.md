# 1.3.2.01 UnsafeRawPointer and UnsafeMutableRawPointer

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct UnsafeRawPointer; struct UnsafeMutableRawPointer
```

**Core definition:** Raw pointers describe addresses without an attached pointee representation; mutability is permission, not uniqueness.

**Parameters return values and failures:** Validate origin, extent, alignment and lifetime before access. A cast does not extend the lifetime of the allocation.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

