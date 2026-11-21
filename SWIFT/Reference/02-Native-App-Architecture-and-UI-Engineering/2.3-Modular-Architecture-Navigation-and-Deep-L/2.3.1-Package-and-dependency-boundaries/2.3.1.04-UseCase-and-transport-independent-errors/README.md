# 2.3.1.04 UseCase and transport independent errors [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct LoadRecordUseCase
```

**Core definition:** A use case applies authorization and domain invariants before delegating to a repository.

**Parameters return values and failures:** Map infrastructure failures without discarding retry/cancellation distinctions. A deep link must call the same authorized use case.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

