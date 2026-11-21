# 1.2.4.02 Unmanaged.passUnretained(_:)

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
Unmanaged<CallbackContext>.passUnretained(context)
```

**Core definition:** This conversion creates no new ownership claim and is appropriate only for a bounded borrowed lifetime.

**Parameters return values and failures:** Keep an independent strong owner through the last callback. Native code storing the pointer extends the required borrow duration.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

