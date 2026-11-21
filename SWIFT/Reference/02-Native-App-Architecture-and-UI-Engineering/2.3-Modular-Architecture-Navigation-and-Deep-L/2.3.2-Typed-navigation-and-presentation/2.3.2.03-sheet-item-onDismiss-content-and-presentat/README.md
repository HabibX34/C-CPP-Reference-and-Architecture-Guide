# 2.3.2.03 sheet(item:onDismiss:content:) and presentation identity

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
.sheet(item: $selection) { item in Detail(item: item) }
```

**Core definition:** Item-based presentation couples visible state with stable item identity.

**Parameters return values and failures:** Clear selection after dismissal. Async completion must not present an item from a retired generation.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

