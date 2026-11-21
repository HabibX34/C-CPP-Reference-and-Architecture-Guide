# 1.3.3.03 withUnsafePointer(to:_:) and withUnsafeMutablePointer(to:_:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
withUnsafePointer(to: value) { pointer in }; withUnsafeMutablePointer(to: &value) { pointer in }
```

**Core definition:** The compiler forms a temporary address for a scoped borrow and can use temporary materialization.

**Parameters return values and failures:** Return a derived value rather than the pointer. Overlapping mutable access violates exclusivity.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

