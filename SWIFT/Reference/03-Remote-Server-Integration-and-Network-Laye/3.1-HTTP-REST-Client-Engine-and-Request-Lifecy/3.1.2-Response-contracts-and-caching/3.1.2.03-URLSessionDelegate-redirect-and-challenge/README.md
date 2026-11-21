# 3.1.2.03 URLSessionDelegate redirect and challenge hooks

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
URLSessionTaskDelegate; URLSessionDelegate
```

**Core definition:** Delegates receive redirect, authentication and lifecycle decisions that async conveniences do not eliminate.

**Parameters return values and failures:** Allowlist redirect origins before preserving credentials. Invoke each completion handler exactly once.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

