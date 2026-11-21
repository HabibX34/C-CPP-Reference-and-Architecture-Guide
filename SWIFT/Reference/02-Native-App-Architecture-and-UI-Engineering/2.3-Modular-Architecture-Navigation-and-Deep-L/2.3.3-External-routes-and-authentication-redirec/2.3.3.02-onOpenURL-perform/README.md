# 2.3.3.02 onOpenURL(perform:)

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
.onOpenURL { url in store.route(url) }
```

**Core definition:** The modifier receives external URLs and forwards them to a central validation/authorization pipeline.

**Parameters return values and failures:** Never interpret the received string as a shell command or trusted filesystem path.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

