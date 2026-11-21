# 1.3.4.02 Data.withUnsafeMutableBytes(_:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
data.withUnsafeMutableBytes { (raw: UnsafeMutableRawBufferPointer) in }
```

**Core definition:** A mutation borrow may trigger Data copy-on-write before providing exclusive writable bytes.

**Parameters return values and failures:** Do not access data through another alias during the closure. Pointer validity ends before subsequent resizing or suspension.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

