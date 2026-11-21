# 1.3.3.02 UnsafeRawBufferPointer and UnsafeMutableRawBufferPointer

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
UnsafeRawBufferPointer(start: pointer, count: byteCount)
```

**Core definition:** A raw buffer uses byte counts rather than element counts, enabling checked byte-level protocol parsing.

**Parameters return values and failures:** The view does not retain its owner. Do not confuse count in bytes with typed element capacity.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

