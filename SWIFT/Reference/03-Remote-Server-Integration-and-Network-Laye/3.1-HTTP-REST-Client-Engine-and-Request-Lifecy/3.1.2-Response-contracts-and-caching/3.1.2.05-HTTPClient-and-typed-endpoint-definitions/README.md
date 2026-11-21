# 3.1.2.05 HTTPClient and typed endpoint definitions [design]

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func send(_ request: URLRequest, budget: Duration) async throws -> HTTPReply
```

**Core definition:** The reference client enforces status, decoded-body budget, bounded retries and an end-to-end deadline.

**Parameters return values and failures:** Returns owned Data and status. It intentionally retries only GET/HEAD with selected status codes, not arbitrary POST requests.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

