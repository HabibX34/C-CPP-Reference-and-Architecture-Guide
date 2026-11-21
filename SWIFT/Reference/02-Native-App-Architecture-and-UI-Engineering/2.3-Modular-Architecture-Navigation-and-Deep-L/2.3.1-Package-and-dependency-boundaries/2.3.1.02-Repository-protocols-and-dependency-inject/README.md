# 2.3.1.02 Repository protocols and dependency injection [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
protocol RecordRepository: Sendable { func load(id: UUID) async throws -> RecordDTO }
```

**Core definition:** A repository boundary hides persistence and transport while stating cancellation and result ownership.

**Parameters return values and failures:** Return Sendable DTOs. Define whether not-found is absence or a typed failure; do not leak mutable model objects.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

