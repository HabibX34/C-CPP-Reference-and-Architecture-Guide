# 1.3.1.03 initialize(to:) and initialize(repeating:count:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func initialize(to value: Pointee); func initialize(repeating: Pointee, count: Int)
```

**Core definition:** Initialization begins object lifetimes in previously uninitialized slots and establishes valid reference ownership.

**Parameters return values and failures:** The destination extent must fit. Do not initialize over already live nontrivial values without destroying or assigning them correctly.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

