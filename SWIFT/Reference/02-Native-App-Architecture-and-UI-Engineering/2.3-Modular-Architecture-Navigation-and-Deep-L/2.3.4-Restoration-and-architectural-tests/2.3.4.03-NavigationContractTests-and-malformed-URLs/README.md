# 2.3.4.03 NavigationContractTests and malformed URLs [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func testDeepLinks() throws
```

**Core definition:** Contract fixtures enumerate valid and malformed links, credential rejection, missing models and authorization failures.

**Parameters return values and failures:** Assert no navigation mutation on rejection and stable results for canonical valid routes.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

