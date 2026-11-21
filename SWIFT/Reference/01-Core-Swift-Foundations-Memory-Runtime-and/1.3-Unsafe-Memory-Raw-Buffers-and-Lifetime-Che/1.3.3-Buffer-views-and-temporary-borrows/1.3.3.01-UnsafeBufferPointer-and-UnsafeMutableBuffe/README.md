# 1.3.3.01 UnsafeBufferPointer and UnsafeMutableBufferPointer

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
UnsafeBufferPointer(start: pointer, count: count)
```

**Core definition:** A typed buffer pairs a pointer with an element count and provides collection operations without owning the allocation.

**Parameters return values and failures:** The full count must be live initialized elements. Mutation requires exclusive access through UnsafeMutableBufferPointer.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

