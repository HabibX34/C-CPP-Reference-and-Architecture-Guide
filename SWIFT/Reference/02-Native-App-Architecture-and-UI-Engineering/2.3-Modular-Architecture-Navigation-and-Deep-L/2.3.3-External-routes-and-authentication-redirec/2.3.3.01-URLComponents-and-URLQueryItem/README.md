# 2.3.3.01 URLComponents and URLQueryItem

[Parent index](../README.md)

**Module / library:** SwiftUI, Foundation; Swift Package Manager

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
URLComponents(url: url, resolvingAgainstBaseURL: false); URLQueryItem
```

**Core definition:** Component parsing avoids ad hoc string splitting and exposes scheme, host, path and query fields.

**Parameters return values and failures:** Enforce an allowlist and duplicate-parameter policy. Percent decoding must not bypass segment validation.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

**Primary sources:** [S32](../../../../../Sources.md#s32) [S33](../../../../../Sources.md#s33)

