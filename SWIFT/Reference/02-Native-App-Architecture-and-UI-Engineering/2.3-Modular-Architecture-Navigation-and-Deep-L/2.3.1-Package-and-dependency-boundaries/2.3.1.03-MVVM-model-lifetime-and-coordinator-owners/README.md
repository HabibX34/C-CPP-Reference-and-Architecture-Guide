# 2.3.1.03 MVVM model lifetime and coordinator ownership [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@MainActor final class ViewModel
```

**Core definition:** The view model owns presentation effects; its coordinator owns route transitions and session lifetime.

**Parameters return values and failures:** Cancel subscriptions when their owner retires. Weak references are useful only when disappearance is an intended state.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

