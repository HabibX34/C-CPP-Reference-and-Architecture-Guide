# 1.3.3.04 withUnsafeBytes(of:_:) and withUnsafeMutableBytes(of:_:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
withUnsafeBytes(of: value) { bytes in }; withUnsafeMutableBytes(of: &value) { bytes in }
```

**Core definition:** These closures expose the native representation temporarily; padding may exist and is not stable serialized data.

**Parameters return values and failures:** Only mutate representations valid for the value's type. Do not persist arbitrary bytes of reference-bearing values.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

