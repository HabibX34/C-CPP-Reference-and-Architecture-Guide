# 1.3.5.01 Span and MutableSpan [Swift 6.2+]

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** Swift 6.2+

**Declaration / syntax / ABI surface**

```text
Span<Element>; MutableSpan<Element>
```

**Core definition:** Swift 6.2 lifetime-dependent views describe borrowed contiguous storage without retaining its owner; MutableSpan additionally requires exclusive access.

**Parameters return values and failures:** Use array.span in a supported compiler. Views cannot escape their storage's lifetime; bounds and originating-storage validity still matter.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

