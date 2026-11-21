# 2.3.4.02 RouteMigration and restoration versioning [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct RestorationEnvelope: Codable { var version: Int; var routes: [Route] }
```

**Core definition:** The envelope identifies schema versions and supplies an explicit migration boundary.

**Parameters return values and failures:** Bound input size and stack depth; reject unsupported versions instead of force-decoding them.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

