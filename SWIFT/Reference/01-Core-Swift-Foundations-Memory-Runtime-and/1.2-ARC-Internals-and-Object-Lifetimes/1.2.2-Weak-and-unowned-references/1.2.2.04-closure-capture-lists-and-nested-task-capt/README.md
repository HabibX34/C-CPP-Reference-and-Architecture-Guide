# 1.2.2.04 closure capture lists and nested task captures

[Parent index](../README.md)

**Module / library:** Swift ARC runtime; Foundation/CoreFoundation on Apple platforms

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
child.action = { [weak root] in root?.name ?? "released" }
```

**Core definition:** Each nested escaping closure has its own capture semantics. A Task created inside a closure may introduce another strong edge.

**Parameters return values and failures:** Inspect both capture levels. A weak outer capture does not automatically weaken every later local capture.

**Complete implementation files**

- [01-Core/ARC.swift](../../../../../Examples/01-Core/ARC.swift)

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

**Primary sources:** [S01](../../../../../Sources.md#s01) [S05](../../../../../Sources.md#s05) [S24](../../../../../Sources.md#s24)

