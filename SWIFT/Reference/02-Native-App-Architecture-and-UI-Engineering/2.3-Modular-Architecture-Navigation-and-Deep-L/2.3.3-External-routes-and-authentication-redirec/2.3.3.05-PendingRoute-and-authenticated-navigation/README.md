# 2.3.3.05 PendingRoute and authenticated navigation [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct PendingRoute: Codable
```

**Core definition:** A pending route stores a validated intent while authentication completes, then revalidates against the new session.

**Parameters return values and failures:** Bind the intent to a session generation and an expiry. Do not preserve tokens in the route payload.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

