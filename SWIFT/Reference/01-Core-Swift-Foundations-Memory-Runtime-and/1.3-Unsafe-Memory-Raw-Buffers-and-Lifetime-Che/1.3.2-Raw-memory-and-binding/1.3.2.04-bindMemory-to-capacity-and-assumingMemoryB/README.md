# 1.3.2.04 bindMemory(to:capacity:) and assumingMemoryBound(to:)

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func bindMemory<T>(to type: T.Type, capacity: Int) -> UnsafeMutablePointer<T>; func assumingMemoryBound<T>(to: T.Type) -> UnsafeMutablePointer<T>
```

**Core definition:** Binding establishes a typed interpretation when permitted. Assuming binding asserts an existing contract and does not establish it.

**Parameters return values and failures:** Never use assumingMemoryBound to legitimize incompatible storage. Keep temporary rebinding inside its scoped operation.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

