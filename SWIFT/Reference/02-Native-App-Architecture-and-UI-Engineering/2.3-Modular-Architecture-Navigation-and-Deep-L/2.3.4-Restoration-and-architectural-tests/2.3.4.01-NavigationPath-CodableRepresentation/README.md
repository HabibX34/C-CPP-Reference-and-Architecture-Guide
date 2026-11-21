# 2.3.4.01 NavigationPath.CodableRepresentation

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
NavigationPath.CodableRepresentation
```

**Core definition:** A path can offer Codable representation only when its elements support encoding.

**Parameters return values and failures:** Treat representation as versioned application data. Unknown or obsolete destinations should fall back safely.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

