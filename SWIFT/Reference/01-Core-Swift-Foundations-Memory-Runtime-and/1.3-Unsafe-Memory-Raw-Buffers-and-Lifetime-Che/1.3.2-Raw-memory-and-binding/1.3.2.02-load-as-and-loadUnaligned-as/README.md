# 1.3.2.02 load(as:) and loadUnaligned(as:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func load<T>(fromByteOffset offset: Int = 0, as type: T.Type) -> T; loadUnaligned(fromByteOffset:as:)
```

**Core definition:** Loads copy bytes into an eligible value. The unaligned overload removes the alignment requirement, not bounds or representation requirements.

**Parameters return values and failures:** Check enough bytes first. For protocol integers perform the specified endian conversion after loading.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

