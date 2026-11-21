# 2.3.2.01 NavigationStack and NavigationPath

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
NavigationStack(path: $routes); NavigationPath()
```

**Core definition:** A stack reconciles destinations against typed route values or heterogeneous path elements.

**Parameters return values and failures:** Keep the path scoped to one scene. Bound restored stack depth before constructing views.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

