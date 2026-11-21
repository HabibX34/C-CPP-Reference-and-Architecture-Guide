# 2.3.1.01 Domain Application Infrastructure and UI modules [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
Domain; Application; Infrastructure; UI
```

**Core definition:** Dependency direction keeps domain rules independent of SDK-specific transport and persistence implementation.

**Parameters return values and failures:** A package should expose only needed interfaces. Reject domain imports of SwiftUI, SQLite handles and URLSession-specific errors.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

