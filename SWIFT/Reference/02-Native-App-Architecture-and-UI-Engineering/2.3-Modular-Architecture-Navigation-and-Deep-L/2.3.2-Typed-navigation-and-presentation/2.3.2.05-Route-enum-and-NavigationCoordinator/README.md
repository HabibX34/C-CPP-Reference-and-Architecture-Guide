# 2.3.2.05 Route enum and NavigationCoordinator [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
enum Route: Hashable, Codable { case record(UUID) }
```

**Core definition:** A route enum makes destinations exhaustive and restoration serializable without encoding framework view objects.

**Parameters return values and failures:** Store only durable IDs and version the surrounding restoration envelope.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

