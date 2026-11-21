# 1.2.1.01 class initialization and strong references

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
final class Owner { let name: String; var child: Child? }
```

**Core definition:** Every strong stored edge contributes ownership of its referent; initialization must establish all required stored state before publication.

**Parameters return values and failures:** Initialize the name and child before sharing. Class reference identity remains shared when the variable is copied.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

