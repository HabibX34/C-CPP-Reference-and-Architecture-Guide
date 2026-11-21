# 1.3.5.06 Ref and MutableRef borrowed values [Swift 6.4+]

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** Swift 6.4+

**Declaration / syntax / ABI surface**

```text
let reference = Ref(value); var mutable = MutableRef(&value)
```

**Core definition:** Swift 6.4 first-class borrowed references store a lifetime dependency on one value; mutable references preserve exclusive access.

**Parameters return values and failures:** Read reference.value or mutate mutable.value within the borrow. They do not make the referent independently owned or Sendable.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

