# 2.3.2.04 openWindow and desktop scene routing [macOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** macOS

**Declaration / syntax / ABI surface**

```text
@Environment(\.openWindow) var openWindow
```

**Core definition:** The desktop environment action routes to identified window scenes rather than invoking AppKit window construction everywhere.

**Parameters return values and failures:** macOS recipe. Pass stable Codable identifiers where supported and define behavior if the target scene is unavailable.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

