# 1.3.5.07 UniqueBox and UniqueArray ownership [Swift 6.4+]

[Parent index](../README.md)

**Module / library:** Swift standard library; Foundation; Darwin/Glibc for C string functions

**Availability:** Swift 6.4+

**Declaration / syntax / ABI surface**

```text
UniqueBox<Value>; UniqueArray<Element>
```

**Core definition:** These Swift 6.4 owners support unique heap storage including noncopyable values, avoiding shared copy-on-write ownership.

**Parameters return values and failures:** Consume ownership deliberately and borrow for inspection. Unique storage does not imply lock-free concurrent mutation.

**Complete implementation files**

- [01-Core/Buffers.swift](../../../../../Examples/01-Core/Buffers.swift)
- [01-Core/NewMemory.swift](../../../../../Examples/01-Core/NewMemory.swift)

**Verification:** Run Buffers.swift with Address Sanitizer on a supported Swift host. Test a truncated length prefix, a declared length above the budget and invalid UTF-8. The valid two-byte payload decodes as OK.

**Primary sources:** [S03](../../../../../Sources.md#s03) [S04](../../../../../Sources.md#s04) [S25](../../../../../Sources.md#s25) [S26](../../../../../Sources.md#s26)

