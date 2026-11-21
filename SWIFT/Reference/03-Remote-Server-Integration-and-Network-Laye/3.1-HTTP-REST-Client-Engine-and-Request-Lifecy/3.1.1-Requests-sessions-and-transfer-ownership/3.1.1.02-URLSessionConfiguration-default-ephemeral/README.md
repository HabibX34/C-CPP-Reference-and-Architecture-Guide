# 3.1.1.02 URLSessionConfiguration default ephemeral and background

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
URLSessionConfiguration.default; .ephemeral; .background(withIdentifier:)
```

**Core definition:** Configuration selects cache/cookie/credential persistence and background-transfer policy before session creation.

**Parameters return values and failures:** The session copies relevant settings. Background sessions require their delegate and app lifecycle integration, not a foreground task kept alive indefinitely.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

