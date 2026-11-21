# 1.3.2.03 storeBytes(of:as:) and copyMemory(from:byteCount:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
storeBytes(of:toByteOffset:as:); func copyMemory(from source: UnsafeRawPointer, byteCount: Int)
```

**Core definition:** Byte operations copy representations without running arbitrary Swift reference ownership transitions.

**Parameters return values and failures:** Use bitwise-safe payloads and valid extents. Do not overwrite a live String or reference with arbitrary bytes.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

