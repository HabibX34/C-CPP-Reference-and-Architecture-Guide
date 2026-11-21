# 2.3.4.04 ModuleDependencyTests and preview fixtures [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
swift package describe --type json
```

**Core definition:** Dependency inspection and isolated previews detect infrastructure leakage into the domain/UI test boundary.

**Parameters return values and failures:** Preview fixtures must not open production stores or call a real backend.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

