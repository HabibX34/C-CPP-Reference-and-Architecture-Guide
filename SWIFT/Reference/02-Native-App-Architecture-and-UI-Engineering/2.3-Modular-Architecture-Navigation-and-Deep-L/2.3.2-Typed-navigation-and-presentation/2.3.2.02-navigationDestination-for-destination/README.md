# 2.3.2.02 navigationDestination(for:destination:)

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
.navigationDestination(for: Route.self) { route in }
```

**Core definition:** The destination registration maps a route type to a view rather than storing live destination views in the model.

**Parameters return values and failures:** Register within the intended stack. Validate model existence and access rights when resolving the route.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

