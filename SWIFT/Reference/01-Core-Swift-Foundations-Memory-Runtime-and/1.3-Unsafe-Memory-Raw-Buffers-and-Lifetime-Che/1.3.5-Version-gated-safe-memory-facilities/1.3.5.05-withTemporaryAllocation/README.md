# 1.3.5.05 withTemporaryAllocation [Swift 6.4+]

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** Swift 6.4+

**Declaration / syntax / ABI surface**

```text
func withTemporaryAllocation<T: ~Copyable, R: ~Copyable, E: Error>(of type: T.Type, capacity: Int, _ body: (inout OutputSpan<T>) throws(E) -> R) throws(E) -> R
```

**Core definition:** The Swift 6.4 scoped safe-buffer facility manages initialization and cleanup rather than exposing arbitrary uninitialized storage.

**Parameters return values and failures:** Select its overload from the pinned SDK interface. The baseline implementation uses withUnsafeTemporaryAllocation with explicit initialization states.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

