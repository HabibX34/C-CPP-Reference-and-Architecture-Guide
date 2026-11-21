# 2.3.3.03 NSUserActivity and universal links

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
NSUserActivity; .onContinueUserActivity(activityType) { activity in }
```

**Core definition:** User activities and universal links carry handoff/association data into the app lifecycle.

**Parameters return values and failures:** Validate activity type and URL host. Domain association does not grant access to a record.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

