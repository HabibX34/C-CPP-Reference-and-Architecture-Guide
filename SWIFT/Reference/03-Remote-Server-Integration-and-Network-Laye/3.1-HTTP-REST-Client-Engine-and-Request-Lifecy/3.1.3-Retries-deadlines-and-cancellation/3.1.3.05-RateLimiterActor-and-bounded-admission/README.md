# 3.1.3.05 RateLimiterActor and bounded admission [design]

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
actor RateLimiterActor
```

**Core definition:** Admission should bound both active requests and queued waiters before allocating transfers.

**Parameters return values and failures:** Cancellation must remove a waiter without leaking a permit. Reject beyond the queue budget rather than accumulating unlimited continuations.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

