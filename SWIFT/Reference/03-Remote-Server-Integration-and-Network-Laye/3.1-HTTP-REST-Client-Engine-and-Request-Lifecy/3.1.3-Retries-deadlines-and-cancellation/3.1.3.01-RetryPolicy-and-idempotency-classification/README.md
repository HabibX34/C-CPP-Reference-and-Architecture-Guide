# 3.1.3.01 RetryPolicy and idempotency classification [design]

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
let replayable = request.httpMethod == nil || request.httpMethod == "GET" || request.httpMethod == "HEAD"
```

**Core definition:** Retry classification is a policy decision based on method semantics, body replayability and the server's contract.

**Parameters return values and failures:** Bound attempts and classify transient failures. Do not retry an unsafe mutation solely because no response arrived.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

