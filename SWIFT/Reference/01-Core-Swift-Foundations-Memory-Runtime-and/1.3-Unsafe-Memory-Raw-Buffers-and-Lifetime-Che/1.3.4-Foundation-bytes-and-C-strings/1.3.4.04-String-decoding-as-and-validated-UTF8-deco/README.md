# 1.3.4.04 String(decoding:as:) and validated UTF8 decoding

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
String(decoding: bytes, as: UTF8.self); String(data: data, encoding: .utf8)
```

**Core definition:** Replacement decoding produces a string even for malformed sequences; the failable initializer supports rejection.

**Parameters return values and failures:** Choose one schema policy explicitly. A byte-stream chunk boundary is not a Unicode scalar boundary.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

