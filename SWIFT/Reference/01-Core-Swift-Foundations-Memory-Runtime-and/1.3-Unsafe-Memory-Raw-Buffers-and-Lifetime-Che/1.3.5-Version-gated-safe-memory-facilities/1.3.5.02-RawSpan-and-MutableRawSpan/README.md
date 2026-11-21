# 1.3.5.02 RawSpan and MutableRawSpan [Swift 6.2+]

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** Swift 6.2+

**Declaration / syntax / ABI surface**

```text
RawSpan; MutableRawSpan
```

**Core definition:** Raw lifetime-checked spans expose byte-oriented access while preserving a dependency on source storage.

**Parameters return values and failures:** Use the exact toolchain's safe load/store APIs and validate protocol fields; a raw view is not a decoded object graph.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

