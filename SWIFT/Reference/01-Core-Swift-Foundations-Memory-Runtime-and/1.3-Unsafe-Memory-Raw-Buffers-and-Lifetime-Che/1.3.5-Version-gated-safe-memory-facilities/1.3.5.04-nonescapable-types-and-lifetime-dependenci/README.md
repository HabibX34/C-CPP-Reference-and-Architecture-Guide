# 1.3.5.04 nonescapable types and lifetime dependencies [Swift 6.2+]

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** Swift 6.2+

**Declaration / syntax / ABI surface**

```text
struct View: ~Escapable
```

**Core definition:** A nonescapable value carries lifetime constraints that prevent it from surviving the borrow on which it depends.

**Parameters return values and failures:** Use supported lifetime syntax for the compiler release. Do not turn a rejected borrow into an unsafe escaping pointer.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

