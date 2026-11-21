# 1.3.5.03 InlineArray [Swift 6.2+]

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** Swift 6.2+

**Declaration / syntax / ABI surface**

```text
var words: [4 of UInt32] = [1, 2, 3, 4]
```

**Core definition:** InlineArray stores a compile-time element count within its enclosing value and can avoid a separate buffer allocation.

**Parameters return values and failures:** The count is a type-level constant, not a runtime capacity. A field can still reside inside a heap-allocated owner.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

